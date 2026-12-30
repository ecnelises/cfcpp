#include "backend/backend.hpp"
#include <bit>

namespace cf::backend {
using namespace ir;

namespace {
struct Arm64 : Encoder {
  using Encoder::Encoder;
  // x9 and x10 hold operands, x11 and x12 are temporaries. x15 materializes
  // large addresses without disturbing the argument registers x0..x7.
  void word(uint32_t w) { out.u32(w); }
  void literal(uint64_t v, int rd = 9) {
    bool inverted = std::popcount(v) > 32;
    if (inverted)
      v = ~v;
    word((inverted ? 0x92800000 : 0xd2800000) | (uint32_t(uint16_t(v)) << 5) |
         rd);
    for (int i = 1; i < 4; ++i)
      if (uint16_t(v >> (16 * i))) {
        auto part = uint16_t((inverted ? ~v : v) >> (16 * i));
        word(0xf2800000 | (i << 21) | (part << 5) | rd);
      }
  }
  void mem(bool load, int reg, int base, int offset, int width,
           bool fp = false) {
    auto shift = std::countr_zero(unsigned(width));
    if (offset % width || offset / width >= 4096) {
      literal(offset, 15);
      word(0x8b2f600f | (base << 5)); // add x15,base,x15
      base = 15;
      offset = 0;
    }
    word(0x39000000u | (uint32_t(shift) << 30) | (uint32_t(fp) << 26) |
         (uint32_t(load) << 22) | ((offset / width) << 10) | (base << 5) | reg);
  }
  void get(int v, int reg = 9) { mem(true, reg, 31, frame.value[v], 8); }
  void save(int v, int reg = 9) { mem(false, reg, 31, frame.value[v], 8); }
  void fp(bool load, int v, int reg = 0) {
    mem(load, reg, 31, frame.value[v], size(types[v]), true);
  }
  void cset(int cc) { word(0x9a9f07e9 | ((cc ^ 1) << 12)); }
  void extend(Type t) {
    if (t == Bool) {
      word(0xf100013f);
      cset(1);
    } else if (size(t) < 8)
      word((sign(t) ? 0x93400129 : 0xd3400129) | ((size(t) * 8 - 1) << 10));
  }
  void atomic_memory(const Inst &x) {
    Type type = x.op == AtomicStore ? types[x.args[1]] : x.type;
    unsigned w = std::countr_zero(unsigned(size(type)));
    uint32_t width = w << 30;
    get(x.args[0], 10);
    if (x.op == AtomicLoad)
      word(width | 0x08dffd49); // ldar x9,[x10]
    else if (x.op == AtomicStore) {
      get(x.args[1]);
      word(width | 0x089ffd49); // stlr x9,[x10]
      return;
    } else {
      bool cas = x.op == AtomicCompare;
      get(x.args[cas ? 2 : 1], 11);
      if (cas) {
        get(x.args[1], 12);
        if (w < 3)
          word(0xd340018c | ((size(type) * 8 - 1) << 10)); // truncate expected
      }
      int loop = out.pos();
      word(width | 0x085ffd49); // ldaxr x9,[x10]
      if (cas) {
        word(0xeb0c013f); // cmp x9,x12
        word(0x54000061); // b.ne clrex
      }
      word(width | 0x080dfd4b); // stlxr w13,x11,[x10]
      word(0x3500000d | (((uint32_t(loop - out.pos()) >> 2) & 0x7ffff) << 5));
      if (cas)
        word(0xd5033f5f); // clrex
    }
    if (sign(type))
      extend(type);
    save(x.dst);
  }
  void jump(int label) {
    branches.emplace_back(out.pos(), label);
    word(0x14000000);
  }
  void copy(const Inst &x) {
    get(x.args[0]);
    get(x.args[1], 10);
    literal(x.imm, 11);
    uint32_t loop = out.pos();
    if (x.op == Copy)
      word(0x3840154c); // ldrb w12,[x10],#1
    word(0x38001520 | (x.op == Copy ? 12 : 10));
    word(0xf100056b);
    word(0x54000001 | (((loop - out.pos()) >> 2 & 0x7ffff) << 5));
  }
  void va_start_cursor(const Inst &x) {
    get(x.args[0], 10);
    auto pointer = [&](int field, int base, int offset) {
      if (offset < 4096)
        word(0x91000009 | (offset << 10) | (base << 5));
      else {
        literal(offset, 15);
        word(0x8b2f6009 | (base << 5)); // add x9,base,x15
      }
      mem(false, 9, 10, field, 8);
    };
    auto &in = frame.incoming;
    if (target.os == Target::Windows) {
      pointer(0, 29, 16 + in.gp * 8 + in.stack);
      return;
    }
    pointer(0, 29, 16 + int(align_up(in.stack, 8)));
    if (target.os == Target::Darwin)
      return;
    // AAPCS64. Offsets are negative relative to the ends of each area.
    pointer(8, 31, frame.register_save + 64);
    pointer(16, 31, frame.register_save + 192);
    literal((uint64_t(uint32_t((in.fp - 8) * 16)) << 32) |
            uint32_t((in.gp - 8) * 8));
    mem(false, 9, 10, 24, 8);
  }
  void va_next(const Inst &x) {
    get(x.args[0], 10);
    if (target.os == Target::Linux) {
      bool vector = floating(x.type);
      int field = vector ? 28 : 24;
      mem(true, 11, 10, field, 4);
      word(0x36000000 | (31 << 19) | (6 << 5) | 11); // tbz w11,#31,stack
      mem(true, 9, 10, vector ? 16 : 8, 8);
      word(0x8b2bc129); // add x9,x9,w11,sxtw
      word(0x1100016b | ((vector ? 16 : 8) << 10));
      mem(false, 11, 10, field, 4);
      word(0x14000004); // b fetch
    }
    mem(true, 9, 10, 0, 8);
    word(0x9100212b); // add x11,x9,#8
    mem(false, 11, 10, 0, 8);
    mem(true, 9, 9, 0, size(x.type));
    if (sign(x.type))
      extend(x.type);
    save(x.dst);
  }
  void arguments() {
    if (frame.register_save >= 0 && target.os == Target::Linux) {
      for (int i = frame.incoming.gp; i < 8; ++i)
        mem(false, i, 31, frame.register_save + 8 * i, 8);
      for (int i = frame.incoming.fp; i < 8; ++i)
        mem(false, i, 31, frame.register_save + 64 + 16 * i, 8, true);
    }
    for (auto &x : frame.fn.code)
      if (x.op == Arg) {
        auto &p = frame.incoming.args.at(x.imm);
        if (p.fp)
          fp(false, x.dst, p.reg);
        else {
          if (p.reg < 0)
            mem(true, 9, 29, p.stack + 16 + frame.incoming_save, p.width);
          else
            word(0xaa0003e9 | (p.reg << 16));
          extend(x.type == Bool ? U8 : x.type);
          save(x.dst);
        }
      }
  }
  void call(const Inst &x) {
    auto sig = frame.call(x);
    for (size_t i = 0; i < sig.args.size(); ++i) {
      int a = x.args[i + (x.op == Indirect)];
      auto &p = sig.args[i];
      if (p.fp)
        fp(true, a, p.reg);
      else if (p.reg < 0) {
        get(a);
        mem(false, 9, 31, p.stack, p.width);
      } else
        get(a, p.reg);
    }
    if (x.op == Call) {
      out.ref(CallTarget, x.symbol);
      word(0x94000000);
    } else {
      get(x.args[0]);
      word(0xd63f0120);
    }
    if (floating(x.type))
      fp(false, x.dst);
    else if (x.dst) {
      word(0xaa0003e9);
      extend(x.type == Bool ? U8 : x.type);
      save(x.dst);
    }
  }
  void cast(const Inst &x) {
    Type from = types[x.args[0]], to = x.type;
    if (floating(from)) {
      fp(true, x.args[0]);
      if (floating(to)) {
        if (from != to)
          word(to == F32 ? 0x1e624000 : 0x1e22c000);
      } else if (to == Bool) {
        word(from == F32 ? 0x1e202008 : 0x1e602008); // fcmp #0.0
        cset(1);
      } else {
        word(0x9e380009 | (from == F64 ? 0x400000 : 0) |
             (sign(to) ? 0 : 0x10000));
        extend(to);
      }
    } else {
      get(x.args[0]);
      if (floating(to))
        word(0x9e220120 | (to == F64 ? 0x400000 : 0) |
             (sign(from) ? 0 : 0x10000));
      else
        extend(to);
    }
    if (floating(to))
      fp(false, x.dst);
    else
      save(x.dst);
  }
  void arithmetic(const Inst &x) {
    int a = x.args[0];
    Type t = types[a];
    if (floating(t)) {
      fp(true, a);
      if (binary(x.op))
        fp(true, x.args[1], 1);
      uint32_t fmt = t == F32 ? 0 : 0x400000;
      if (comparison(x.op)) {
        word(0x1e212000 | fmt);
        constexpr int cc[] = {0, 1, 4, 9, 12, 10};
        cset(cc[x.op - Eq]);
        save(x.dst);
      } else {
        constexpr uint32_t codes[] = {0x1e212800, 0x1e213800, 0x1e210800,
                                      0x1e211800};
        word(fmt | (x.op == Neg    ? 0x1e214000
                    : x.op == Sqrt ? 0x1e21c000
                                   : codes[x.op - Add]));
        fp(false, x.dst);
      }
      return;
    }
    get(a);
    if (binary(x.op))
      get(x.args[1], 10);
    switch (x.op) {
    case Neg:
      word(0xcb0903e9);
      break;
    case Clz:
    case Ctz: {
      int width = 8 * size(t);
      if (x.op == Ctz) {
        // Place padding on the low side before RBIT. CLZ then counts
        // those extra bits even when the operand is zero.
        if (width != 64)
          word(0xd3400129 | (width << 16) |
               ((width - 1) << 10)); // lsl x9,x9,#padding
        word(0xdac00129);            // rbit x9,x9
      }
      word(0xdac01129); // clz x9,x9
      if (width != 64)
        word(0xd1000129 | ((64 - width) << 10)); // sub x9,x9,#padding
      break;
    }
    case Popcount:
      word(0x9e670120); // fmov d0,x9
      word(0x0e205800); // cnt v0.8b,v0.8b
      word(0x0e31b800); // addv b0,v0.8b
      word(0x0e013c09); // umov w9,v0.b[0]
      break;
    case Not:
      word(0xaa2903e9);
      break;
    case Add:
      word(0x8b0a0129);
      break;
    case Sub:
      word(0xcb0a0129);
      break;
    case Mul:
      word(0x9b0a7d29);
      break;
    case Div:
    case Mod:
      word((sign(t) ? 0x9aca0d20 : 0x9aca0920) | (x.op == Div ? 9 : 11));
      if (x.op == Mod)
        word(0x9b0aa569);
      break;
    case BitAnd:
      word(0x8a0a0129);
      break;
    case BitOr:
      word(0xaa0a0129);
      break;
    case BitXor:
      word(0xca0a0129);
      break;
    case Shl:
      word(0x9aca2129);
      break;
    case Shr:
      word(sign(t) ? 0x9aca2929 : 0x9aca2529);
      break;
    default: {
      constexpr int sc[] = {0, 1, 11, 13, 12, 10}, uc[] = {0, 1, 3, 9, 8, 2};
      word(0xeb0a013f);
      cset((sign(t) ? sc : uc)[x.op - Eq]);
    }
    }
    if (!comparison(x.op))
      extend(t);
    save(x.dst);
  }
  void jump_context(const Inst &x) {
    bool restore = x.op == RestoreContext;
    get(x.args[0], 10);
    if (restore) {
      get(x.args[1]);
      word(0x35000049); // cbnz w9,.+8
      word(0x52800029); // mov w9,#1
      extend(I32);
    }
    mem(restore, 29, 10, 8, 8);
    for (int i = 0; i < 10; ++i)
      mem(restore, 19 + i, 10, 24 + 8 * i, 8);
    for (int i = 0; i < 8; ++i)
      mem(restore, 8 + i, 10, 104 + 8 * i, 8, true);
    if (restore) {
      mem(true, 11, 10, 0, 8);
      word(0x9100017f); // mov sp,x11
      mem(true, 11, 10, 16, 8);
      word(0xd61f0160); // br x11
      return;
    }
    word(0x910003e9); // mov x9,sp
    mem(false, 9, 10, 0, 8);
    word(0x10000069); // adr x9,.+12
    mem(false, 9, 10, 16, 8);
    word(0xaa1f03e9); // mov x9,xzr
    save(x.dst);
  }
  void run() {
    if (frame.incoming_save) {
      word(0xd10003ff | (frame.incoming_save << 10));
      for (int i = frame.incoming.gp; i < 8; ++i)
        mem(false, i, 31, 8 * i, 8);
    }
    word(0xa9bf7bfd);
    word(0x910003fd); // save fp,lr
    if (target.os == Target::Windows && frame.bytes >= 4096) {
      // Advance the Windows guard page without touching x0..x7.
      literal(frame.bytes / 4096, 15);
      word(0xd14007ff); // sub sp,sp,#4096
      word(0xf90003ff); // str xzr,[sp]
      word(0xf10005ef); // subs x15,x15,#1
      word(0x54ffffa1); // b.ne -12
      if (frame.bytes % 4096)
        word(0xd10003ff | ((frame.bytes % 4096) << 10));
    } else if (frame.bytes >= 4096) {
      literal(frame.bytes, 15);
      word(0xcb2f63ff);
    } else if (frame.bytes)
      word(0xd10003ff | (frame.bytes << 10));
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
        literal(normalize(x.imm, x.type));
        save(x.dst);
        break;
      case FrameAddress:
        word(0xaa1d03e9); // mov x9,x29
        save(x.dst);
        break;
      case Alloc: {
        int offset = frame.object[x.dst] + (x.extra > 16 ? x.extra - 16 : 0);
        if (offset < 4096)
          word(0x910003e9 | (offset << 10));
        else {
          literal(offset, 15);
          word(0x8b2f63e9);
        }
        if (x.extra > 16) {
          literal(~uint64_t(x.extra - 1), 15);
          word(0x8a0f0129); // and x9, x9, x15
        }
        save(x.dst);
        break;
      }
      case ThreadAddr:
      case Addr:
        if (x.op == Addr) {
          out.ref(Page, x.symbol);
          word(0x90000009); // adrp x9,symbol
          out.ref(PageOff, x.symbol);
          word(0x91000129); // add x9,x9,:lo12:symbol
        } else if (target.os == Target::Darwin) {
          out.ref(TlvPage, x.symbol);
          word(0x90000000); // adrp x0,symbol@TLVPPAGE
          out.ref(TlvPageOff, x.symbol);
          word(0xf9400000); // ldr x0,[x0,symbol@TLVPPAGEOFF]
          word(0xf9400009); // ldr x9,[x0]
          word(0xd63f0120); // blr x9
          word(0xaa0003e9); // mov x9,x0
        } else {
          bool win = target.os == Target::Windows;
          if (win) {
            out.ref(Page, "_tls_index");
            word(0x90000009);
            out.ref(PageOff, "_tls_index");
            word(0x91000129);
            mem(true, 9, 9, 0, 4);    // ldr w9,[x9]
            mem(true, 10, 18, 88, 8); // ldr x10,[x18,#88]
            word(0xf8697949);         // ldr x9,[x10,x9,lsl #3]
          } else
            word(0xd53bd049); // mrs x9,TPIDR_EL0
          out.ref(win ? SectionHi : ThreadHi, x.symbol);
          word(0x91400129); // add x9,x9,#hi12,lsl #12
          out.ref(win ? SectionLo : ThreadLo, x.symbol);
          word(0x91000129); // add x9,x9,#lo12
        }
        if (x.imm) {
          literal(x.imm, 10);
          word(0x8b0a0129);
        }
        save(x.dst);
        break;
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
        word(0xd53b4429); // mrs x9,fpsr
        word(0xd53b440a); // mrs x10,fpcr
        word(0xaa0a8129); // orr x9,x9,x10,lsl #32
        save(x.dst);
        break;
      case FenvSet:
        get(x.args[0]);
        word(0xd360fd2a); // lsr x10,x9,#32
        word(0xd51b440a); // msr fpcr,x10
        word(0xd51b4429); // msr fpsr,x9
        break;
      case AtomicFence:
        word(0xd5033bbf); // dmb ish
        break;
      case Load:
        get(x.args[0]);
        mem(true, 9, 9, 0, size(x.type));
        if (sign(x.type))
          extend(x.type);
        save(x.dst);
        break;
      case Store:
        get(x.args[0]);
        get(x.args[1], 10);
        mem(false, 10, 9, 0, size(types[x.args[1]]));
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
        word(0xb4000049);
        jump(x.label());
        jump(x.extra);
        break;
      case Breakpoint:
      case Trap:
        word(0xd4200000);
        break;
      case Ret:
        if (!x.args.empty()) {
          if (floating(frame.fn.result))
            fp(true, x.args[0]);
          else
            get(x.args[0], 0);
        }
        word(0x910003bf);
        word(0xa8c17bfd);
        if (frame.incoming_save)
          word(0x910003ff | (frame.incoming_save << 10));
        word(0xd65f03c0);
        break;
      default:
        arithmetic(x);
      }
    }
    for (auto [offset, label] : branches) {
      int64_t delta = int64_t(labels.at(label)) - offset;
      if (delta < -(1 << 27) || delta >= (1 << 27))
        fail("arm64 branch out of range");
      out.patch(offset, 0x14000000 | ((delta >> 2) & 0x3ffffff));
    }
  }
};
} // namespace
void arm64(Image &im, const Function &f) { Arm64(im, f).run(); }
} // namespace cf::backend
