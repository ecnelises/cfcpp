#include "backend/backend.hpp"
#include <climits>

namespace cf::backend {
using namespace ir;

namespace {
struct RV64 : Encoder {
  using Encoder::Encoder;
  // RV64IMAFD, LP64D. t0/t1 hold operands, t2 is scratch. t6 is reserved
  // for address formation and never used as a live value across operations.
  enum Reg {
    zero = 0,
    ra = 1,
    sp = 2,
    a = 5,
    b = 6,
    c = 7,
    fp = 8,
    a0 = 10,
    temp = 31
  };
  static uint32_t enc_i(int op, int rd, int f, int rs, int imm) {
    return (uint32_t(imm) << 20) | (rs << 15) | (f << 12) | (rd << 7) | op;
  }
  void i(int rd, int rs, int imm, int f = 0, int op = 0x13) {
    out.u32(enc_i(op, rd, f, rs, imm));
  }
  void r(int rd, int rs1, int rs2, int f = 0, int high = 0, int op = 0x33) {
    out.u32((uint32_t(high) << 25) | (rs2 << 20) | (rs1 << 15) | (f << 12) |
            (rd << 7) | op);
  }
  void cond(int rs1, int rs2, int delta, bool ne = false) {
    uint32_t d = delta;
    out.u32(((d & 4096) << 19) | ((d & 0x7e0) << 20) | (rs2 << 20) |
            (rs1 << 15) | (ne ? 0x1000 : 0) | ((d & 30) << 7) |
            ((d & 2048) >> 4) | 0x63);
  }
  void jump(int label) {
    branches.emplace_back(out.pos(), label);
    out.pad(8); // auipc t4,hi; jalr zero,t4,lo
  }
  void literal(int rd, int64_t v) {
    if (v >= -2048 && v < 2048) {
      i(rd, zero, int(v));
      return;
    }
    int lo = (int(v & 4095) ^ 2048) - 2048;
    int64_t hi = (v >> 12) + (lo < 0);
    if (hi >= -524288 && hi < 524288)
      out.u32((uint32_t(hi) << 12) | (rd << 7) | 0x37);
    else {
      literal(rd, hi);
      i(rd, rd, 12, 1);
    }
    if (lo)
      i(rd, rd, lo);
  }
  void add_offset(int rd, int base, int offset) {
    if (offset >= -2048 && offset < 2048)
      i(rd, base, offset);
    else {
      literal(temp, offset);
      r(rd, base, temp);
    }
  }
  void mem(bool load, int reg, int base, int offset, Type t = I64,
           bool floating_reg = false) {
    if (offset < -2048 || offset >= 2048) {
      add_offset(temp, base, offset);
      base = temp;
      offset = 0;
    }
    int f = size(t) == 8 ? 3 : size(t) == 4 ? 2 : size(t) == 2 ? 1 : 0;
    if (load) {
      if (!floating_reg && !sign(t) && f < 3)
        f |= 4;
      i(reg, base, offset, f, floating_reg ? 7 : 3);
    } else {
      uint32_t d = offset;
      out.u32(((d & 0xfe0) << 20) | (reg << 20) | (base << 15) | (f << 12) |
              ((d & 31) << 7) | (floating_reg ? 0x27 : 0x23));
    }
  }
  void get(int id, int reg = a) { mem(true, reg, sp, frame.value[id]); }
  void save(int id, int reg = a) { mem(false, reg, sp, frame.value[id]); }
  void floating_stack(bool load, int id, int reg = 0) {
    mem(load, reg, sp, frame.value[id], types[id], true);
  }
  void extend(Type t) {
    if (t == Bool)
      r(a, zero, a, 3);
    else if (t == I32)
      i(a, a, 0, 0, 0x1b);
    else if (t == U8)
      i(a, a, 255, 7);
    else if (size(t) < 8) {
      int n = 64 - 8 * size(t);
      i(a, a, n, 1);
      i(a, a, n | (sign(t) ? 0x400 : 0), 5);
    }
  }
  void fence() { out.u32(0x0330000f); } // fence rw,rw
  void atomic_memory(const Inst &x) {
    get(x.args[0]);
    if (x.op == AtomicLoad || x.op == AtomicStore) {
      fence();
      if (x.op == AtomicLoad)
        mem(true, a, a, 0, x.type);
      else {
        get(x.args[1], b);
        mem(false, b, a, 0, types[x.args[1]]);
      }
      fence();
      if (x.dst)
        save(x.dst);
      return;
    }
    bool cas = x.op == AtomicCompare;
    int bytes = size(x.type), width = bytes == 8 ? 3 : 2;
    get(x.args[cas ? 2 : 1], b);
    if (cas)
      get(x.args[1], c);
    if (bytes >= 4) {
      if (!cas)
        r(a, a, b, width, 7, 0x2f); // amoswap.w/d.aqrl
      else {
        if (bytes == 4)
          i(c, c, 0, 0, 0x1b); // lr.w sign extends
        int loop = out.pos();
        r(28, a, zero, width, 11, 0x2f); // lr.w/d.aqrl
        cond(28, c, 12, true);
        r(29, a, b, width, 13, 0x2f); // sc.w/d.rl
        cond(29, zero, loop - int(out.pos()), true);
        i(a, 28, 0);
      }
    } else {
      // Mask the target lane in a reserved aligned word. On contention
      // retry the entire merge, including the neighboring bytes.
      i(30, a, 3, 7);
      i(30, 30, 3, 1);
      i(a, a, -4, 7);
      literal(temp, bytes == 1 ? 255 : 65535);
      r(b, b, temp, 7);
      if (cas)
        r(c, c, temp, 7);
      r(b, b, 30, 1);
      r(12, temp, 30, 1);
      i(12, 12, -1, 4);
      int loop = out.pos();
      r(28, a, zero, 2, 11, 0x2f);
      r(11, 28, 30, 5);
      r(11, 11, temp, 7);
      if (cas)
        cond(11, c, 20, true);
      r(29, 28, 12, 7);
      r(29, 29, b, 6);
      r(13, a, 29, 2, 13, 0x2f);
      cond(13, zero, loop - int(out.pos()), true);
      i(a, 11, 0);
    }
    extend(x.type);
    save(x.dst);
  }
  void va_start_cursor(const Inst &x) {
    get(x.args[0], b);
    add_offset(a, fp,
               frame.incoming.stack - frame.incoming_save +
                   frame.incoming.gp * 8);
    mem(false, a, b, 0);
  }
  void va_next(const Inst &x) {
    get(x.args[0], b);
    mem(true, a, b, 0);
    i(c, a, 8);
    mem(false, c, b, 0);
    mem(true, a, a, 0, x.type);
    save(x.dst);
  }
  void arguments() {
    if (frame.incoming_save)
      for (int i = frame.incoming.gp; i < 8; ++i)
        mem(false, a0 + i, fp, 8 * i - frame.incoming_save);
    for (auto &x : frame.fn.code)
      if (x.op == Arg) {
        auto &p = frame.incoming.args.at(x.imm);
        if (p.fp)
          floating_stack(false, x.dst, p.reg);
        else {
          if (p.reg < 0)
            mem(true, a, fp, p.stack);
          else
            i(a, p.reg, 0);
          extend(x.type);
          save(x.dst);
        }
      }
  }
  void call(const Inst &x) {
    auto sig = frame.call(x);
    for (size_t k = 0; k < sig.args.size(); ++k) {
      int id = x.args[k + (x.op == Indirect)];
      auto &p = sig.args[k];
      if (p.fp)
        floating_stack(true, id, p.reg);
      else {
        int rd = p.reg < 0 ? a : p.reg;
        get(id, rd);
        if (types[id] == U32)
          i(rd, rd, 0, 0, 0x1b);
        if (p.reg < 0)
          mem(false, rd, sp, p.stack);
      }
    }
    if (x.op == Call) {
      out.ref(CallTarget, x.symbol);
      out.u32(0x97);
      i(ra, ra, 0, 0, 0x67);
    } else {
      get(x.args[0]);
      i(ra, a, 0, 0, 0x67);
    }
    if (floating(x.type))
      floating_stack(false, x.dst, a0);
    else if (x.dst) {
      i(a, a0, 0);
      extend(x.type);
      save(x.dst);
    }
  }
  void copy(const Inst &x) {
    get(x.args[0]);
    get(x.args[1], b);
    literal(c, x.imm);
    int p = out.pos();
    if (x.op == Copy) {
      mem(true, 28, b, 0, U8);
      i(b, b, 1);
    }
    mem(false, x.op == Copy ? 28 : b, a, 0, U8);
    i(a, a, 1);
    i(c, c, -1);
    cond(c, zero, p - int(out.pos()), true);
  }
  void cast(const Inst &x) {
    Type from = types[x.args[0]], to = x.type;
    if (floating(from)) {
      floating_stack(true, x.args[0]);
      if (floating(to)) {
        if (from != to)
          r(0, 0, from == F64, to == F32 ? 7 : 0, 0x20 + (to == F64), 0x53);
      } else if (to == Bool) {
        r(1, zero, 0, 0, 0x78 + (from == F64), 0x53); // fmv.d.x ft1,zero
        r(a, 0, 1, 2, 0x50 + (from == F64), 0x53);    // feq
        i(a, a, 1, 4);
      } else {
        r(a, 0, sign(to) ? 2 : 3, 1, 0x60 + (from == F64),
          0x53); // fcvt.l[u],rtz
        extend(to);
      }
    } else {
      get(x.args[0]);
      if (floating(to))
        r(0, a, sign(from) ? 2 : 3, 7, 0x68 + (to == F64), 0x53);
      else
        extend(to);
    }
    if (floating(to))
      floating_stack(false, x.dst);
    else
      save(x.dst);
  }
  // RV64IMAFD does not imply Zbb. Halve the search interval at each
  // step. The last bit distinguishes an all-zero input from a single bit.
  void count_zeros(int width, bool trailing) {
    i(b, zero, trailing ? 1 : width);
    for (int n = width / 2; n; n /= 2) {
      if (trailing)
        i(c, a, 64 - n, 1);
      else
        i(c, a, n, 5);
      cond(c, zero, 12, trailing);
      if (trailing)
        i(a, a, n, 5);
      else
        i(a, c, 0);
      i(b, b, trailing ? n : -n);
    }
    if (trailing)
      i(a, a, 1, 7);
    r(a, b, a, 0, 32);
  }
  void population() {
    // Combine adjacent bit fields and collect the per-byte sums.
    i(b, a, 1, 5);
    literal(c, UINT64_MAX / 3);
    r(b, b, c, 7);
    r(a, a, b, 0, 32);
    i(b, a, 2, 5);
    literal(c, UINT64_MAX / 5);
    r(a, a, c, 7);
    r(b, b, c, 7);
    r(a, a, b);
    i(b, a, 4, 5);
    r(a, a, b);
    literal(c, UINT64_MAX / 17);
    r(a, a, c, 7);
    literal(c, UINT64_MAX / 255);
    r(a, a, c, 0, 1);
    i(a, a, 56, 5);
  }
  void arithmetic(const Inst &x) {
    Type t = types[x.args[0]];
    if (floating(t)) {
      floating_stack(true, x.args[0]);
      if (binary(x.op))
        floating_stack(true, x.args[1], 1);
      int fmt = t == F64;
      if (comparison(x.op)) {
        constexpr int kinds[] = {2, 2, 1, 0, 1, 0};
        bool rev = x.op == Gt || x.op == Ge;
        r(a, rev, !rev, kinds[x.op - Eq], 0x50 + fmt, 0x53);
        if (x.op == Ne)
          i(a, a, 1, 4);
        save(x.dst);
      } else {
        if (x.op == Neg)
          r(0, 0, 0, 1, 0x10 + fmt, 0x53);
        else if (x.op == Sqrt)
          r(0, 0, 0, 7, 0x2c + fmt, 0x53);
        else
          r(0, 0, 1, 7, 4 * (x.op - Add) + fmt, 0x53);
        floating_stack(false, x.dst);
      }
      return;
    }
    get(x.args[0]);
    if (binary(x.op))
      get(x.args[1], b);
    switch (x.op) {
    case Neg:
      r(a, zero, a, 0, 32);
      break;
    case Clz:
    case Ctz:
      count_zeros(8 * size(t), x.op == Ctz);
      break;
    case Popcount:
      population();
      break;
    case Not:
      i(a, a, -1, 4);
      break;
    case Add:
      r(a, a, b);
      break;
    case Sub:
      r(a, a, b, 0, 32);
      break;
    case Mul:
      r(a, a, b, 0, 1);
      break;
    case Div:
      r(a, a, b, sign(t) ? 4 : 5, 1);
      break;
    case Mod:
      r(a, a, b, sign(t) ? 6 : 7, 1);
      break;
    case BitAnd:
      r(a, a, b, 7);
      break;
    case BitOr:
      r(a, a, b, 6);
      break;
    case BitXor:
      r(a, a, b, 4);
      break;
    case Shl:
      r(a, a, b, 1);
      break;
    case Shr:
      r(a, a, b, 5, sign(t) ? 32 : 0);
      break;
    case Eq:
    case Ne:
      r(a, a, b, 4);
      if (x.op == Eq)
        i(a, a, 1, 3);
      else
        r(a, zero, a, 3);
      break;
    default: {
      bool rev = x.op == Gt || x.op == Le;
      r(a, rev ? b : a, rev ? a : b, sign(t) ? 2 : 3);
      if (x.op == Le || x.op == Ge)
        i(a, a, 1, 4);
    }
    }
    if (!comparison(x.op))
      extend(t);
    save(x.dst);
  }
  void jump_context(const Inst &x) {
    bool restore = x.op == RestoreContext;
    get(x.args[0], b);
    if (restore) {
      get(x.args[1]);
      cond(a, zero, 8, true);
      i(a, zero, 1);
      extend(I32);
    }
    mem(restore, fp, b, 8);
    // The integer and floating-point save sets both use registers
    // 8, 9, and 18 through 27. s0 is the frame pointer saved above.
    for (int i = 0; i < 12; ++i) {
      int reg = i < 2 ? 8 + i : 16 + i;
      if (i)
        mem(restore, reg, b, 16 + 8 * i);
      mem(restore, reg, b, 112 + 8 * i, F64, true);
    }
    mem(restore, sp, b, 0);
    if (restore) {
      mem(true, c, b, 16);
      i(zero, c, 0, 0, 0x67); // jalr zero,0(t2)
      return;
    }
    out.u32((a << 7) | 0x17); // auipc t0,0
    i(a, a, 16);
    mem(false, a, b, 16);
    i(a, zero, 0);
    save(x.dst);
  }
  void run() {
    add_offset(sp, sp, -frame.bytes - 16 - frame.incoming_save);
    mem(false, ra, sp, frame.bytes + 8);
    mem(false, fp, sp, frame.bytes);
    add_offset(fp, sp, frame.bytes + 16 + frame.incoming_save);
    arguments();
    for (auto &x : frame.fn.code) {
      note(x);
      switch (x.op) {
      case Arg:
      case Nop:
        break;
      case Label:
        labels[x.label()] = out.pos();
        break;
      case Const:
        literal(a, normalize(x.imm, x.type));
        save(x.dst);
        break;
      case FrameAddress:
        i(a, fp, 0);
        save(x.dst);
        break;
      case Alloc: {
        int offset = frame.object[x.dst] + (x.extra > 16 ? x.extra - 16 : 0);
        add_offset(a, sp, offset);
        if (x.extra > 16) {
          literal(b, ~uint64_t(x.extra - 1));
          r(a, a, b, 7); // and a, a, b
        }
        save(x.dst);
        break;
      }
      case ThreadAddr:
      case Addr: {
        if (x.op == ThreadAddr) {
          out.ref(ThreadHi, x.symbol);
          out.u32(0x2b7); // lui t0,%tprel_hi
          out.ref(ThreadAdd, x.symbol);
          r(a, a, 4); // add t0,t0,tp,%tprel_add
          out.ref(ThreadLo, x.symbol);
          i(a, a, 0);
        } else {
          string local = ".Lcfcpp.pcrel." + to_string(out.pos());
          image.symbols.push_back({local, Text, out.pos(), 0, true});
          out.ref(Hi20, x.symbol);
          out.u32(0x297); // auipc t0
          out.ref(Lo12, local);
          i(a, a, 0);
        }
        if (x.imm) {
          literal(b, x.imm);
          r(a, a, b);
        }
        save(x.dst);
        break;
      }
      case VaStart:
        va_start_cursor(x);
        break;
      case VaArg:
        va_next(x);
        break;
      case VaEnd:
        break;
      case VaCopy:
        copy(Inst{Copy, Void, 0, x.args, target.va_list_size()});
        break;
      case BitCast:
        get(x.args[0]);
        extend(x.type);
        save(x.dst);
        break;
      case AtomicLoad:
      case AtomicStore:
      case AtomicExchange:
      case AtomicCompare:
        atomic_memory(x);
        break;
      case SaveContext:
      case RestoreContext:
        jump_context(x);
        break;
      case FenvGet:
        i(a, zero, 3, 2, 0x73); // frcsr t0
        save(x.dst);
        break;
      case FenvSet:
        get(x.args[0]);
        i(zero, a, 3, 1, 0x73); // fscsr t0
        break;
      case AtomicFence:
        fence();
        break;
      case Load:
        get(x.args[0]);
        mem(true, a, a, 0, x.type);
        save(x.dst);
        break;
      case Store:
        get(x.args[0]);
        get(x.args[1], b);
        mem(false, b, a, 0, types[x.args[1]]);
        break;
      case Copy:
      case Fill:
        copy(x);
        break;
      case Cast:
        cast(x);
        break;
      case Call:
      case Indirect:
        call(x);
        break;
      case Jump:
        jump(x.label());
        break;
      case Branch:
        get(x.args[0]);
        cond(a, zero, 12);
        jump(x.label());
        jump(x.extra);
        break;
      case Breakpoint:
      case Trap:
        out.u32(0x00100073);
        break;
      case Ret:
        if (!x.args.empty()) {
          if (floating(frame.fn.result))
            floating_stack(true, x.args[0], a0);
          else {
            get(x.args[0], a0);
            if (frame.fn.result == U32)
              i(a0, a0, 0, 0, 0x1b);
          }
        }
        mem(true, ra, fp, -8 - frame.incoming_save);
        i(sp, fp, 0);
        mem(true, fp, fp, -16 - frame.incoming_save);
        i(zero, ra, 0, 0, 0x67);
        break;
      default:
        arithmetic(x);
      }
    }
    for (auto [offset, label] : branches) {
      int64_t delta = int64_t(labels.at(label)) - offset;
      if (delta > INT_MAX - 2048)
        fail("RV64 branch out of range");
      out.patch(offset,
                ((uint32_t(delta) + 2048) & 0xfffff000) | (29 << 7) | 0x17);
      out.patch(offset + 4, enc_i(0x67, zero, 0, 29, int(delta)));
    }
  }
};
} // namespace
void rv64(Image &im, const Function &f) { RV64(im, f).run(); }
} // namespace cf::backend
