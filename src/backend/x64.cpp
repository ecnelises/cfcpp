#include "backend/backend.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::backend {
using namespace ir;

// A block-local value need not have a stack slot. Walk intervals backwards
// so the next use of a scratch register and the next clobber are both
// known when selecting a home. Reads precede the destination write, so
// an interval may end at the instruction starting the next one.
void Frame::assign_x64(const vector<int> &last, const vector<bool> &permanent) {
  const auto &code = fn.code;
  registers.assign(types.size(), -1);
  rematerialize.assign(types.size(), -1);
  // LDMXCSR consumes a memory operand directly, unlike get(). Mark the
  // operand even when its defining block follows the use in code order.
  vector<bool> memory_only(types.size());
  for (const auto &x : code)
    if (x.op == FenvSet)
      memory_only[x.args[0]] = true;
  int fence = int(code.size());
  int entry_end = fence;
  int next[] = {fence, fence, fence, fence};
  for (int i = fence - 1; i >= 0; --i) {
    const auto &x = code[i];
    int v = x.dst;
    if (x.op == Arg && last[v] < 0) {
      // No read requires a home or an incoming copy.
      registers[v] = 0;
      continue;
    }
    if ((x.op == Const && !floating(x.type) && !memory_only[v]) ||
        (x.op == Alloc && x.extra <= 16)) {
      rematerialize[v] = i;
      continue;
    }
    if (v && !permanent[v] && last[v] > i && last[v] <= fence &&
        !floating(x.type) && x.op != FenvGet && x.op != SaveContext) {
      int end = last[v];
      const auto &use = code[end];
      // Most integer operations consume their first input in RAX.
      // Their predecessor has already produced the desired value there.
      if (end == i + 1 && use.args[0] == v &&
          (use.op == Load || use.op == AtomicLoad || use.op == Store ||
           use.op == Ret || use.op == Branch || use.op == BitCast ||
           (use.op >= Cast && use.op <= Ge)))
        registers[v] = 0;
      else {
        // Calls fill R8 and R9 before consuming all operands. R10 and
        // R11 remain available up to the call (including the indirect
        // target loaded last), except that a vector result needs its
        // destination pointer again after the call.
        int first = 8;
        if (end == fence) {
          bool call = use.op == Call || use.op == Indirect;
          first = call && !use.vector_call.register_result() ? 10 : 12;
        }
        for (int reg = first; reg < 12; ++reg)
          if (end <= next[reg - 8]) {
            registers[v] = int8_t(reg);
            next[reg - 8] = i;
            break;
          }
      }
    }
    // These sequences use the scratch registers, rely on a memory
    // operand, or allow control to return from a different frame.
    switch (x.op) {
    case Label:
      entry_end = i;
      break;
    case Call:
    case Indirect:
    case Copy:
    case Fill:
    case VaCopy:
    case SaveContext:
    case RestoreContext:
    case X86Cpuid:
    case X86Timestamp:
    case FenvSet:
      fence = i;
      break;
    default:
      break;
    }
  }
  // Arg instructions may be interleaved with other code, but the ABI
  // inputs are all copied in the prologue. Their intervals therefore
  // begin before instruction zero. R10 and R11 hold no incoming values
  // on either x64 ABI and survive up to the first call's argument setup.
  if (fence < int(code.size())) {
    const auto &stop = code[fence];
    if ((stop.op == Call || stop.op == Indirect) &&
        !stop.vector_call.register_result())
      ++fence;
  }
  for (int i = 0; i < entry_end && i < fence; ++i) {
    const auto &x = code[i];
    if (x.op != Arg || floating(x.type) || incoming.args[x.imm].lanes)
      continue;
    int v = x.dst, end = last[v];
    if (end < 0 || end >= entry_end || end >= fence || memory_only[v])
      continue;
    for (int reg = 10; reg < 12; ++reg)
      if (end <= next[reg - 8]) {
        registers[v] = int8_t(reg);
        next[reg - 8] = -1;
        break;
      }
  }

  // Give frequently read values a home that survives a call. Save a
  // register only if its uses justify a push and one pop per return.
  // An argument is copied at entry even if its Arg occurs much later.
  // Values spanning blocks (including loop back edges) therefore get
  // exclusive homes. Block-local intervals can instead share a register.
  constexpr size_t count = x64_preserved.size();
  struct Plan {
    uint64_t weight = 0;
    int end = -1;
    vector<int> values;
  };
  std::array<Plan, count> shared, exclusive;
  uint64_t cost = 1;
  bool calls = false;
  vector<int> uses(types.size());
  for (auto &x : code) {
    if (x.op == SaveContext || x.op == RestoreContext)
      return;
    calls |= x.op == Call || x.op == Indirect;
    cost += x.op == Ret;
    for (int v : x.args)
      ++uses[v];
  }
  if (!calls)
    return;
  for (int i = 0; i < int(code.size()); ++i) {
    auto &x = code[i];
    int v = x.dst;
    if (!v || !uses[v] || registers[v] >= 0 || rematerialize[v] >= 0 ||
        floating(x.type) || memory_only[v] || x.op == FenvGet)
      continue;
    uint64_t weight = uint64_t(uses[v]) + 1;
    if (permanent[v]) {
      auto &plan = *std::ranges::min_element(exclusive, {}, &Plan::weight);
      if (weight > plan.weight) {
        plan.weight = weight;
        plan.values = {v};
      }
    } else {
      for (auto &plan : shared)
        if (plan.end <= i) {
          plan.values.push_back(v);
          plan.weight += weight;
          plan.end = last[v];
          break;
        }
    }
  }
  while (saved_gp < count) {
    auto &a = *std::ranges::max_element(exclusive, {}, &Plan::weight);
    auto &b = *std::ranges::max_element(shared, {}, &Plan::weight);
    auto &plan = a.weight >= b.weight ? a : b;
    if (plan.weight <= cost)
      break;
    auto reg = x64_preserved[saved_gp++];
    for (int v : plan.values)
      registers[v] = int8_t(reg);
    plan.weight = 0;
  }
}

namespace {
struct X64 : Encoder {
  using Encoder::Encoder;
  static constexpr int ax = 0, cx = 1, dx = 2, sp = 4, bp = 5;
  void bytes(std::initializer_list<unsigned> data) {
    for (auto b : data)
      out.u8(b);
  }
  void rex(bool wide, int reg, int rm) {
    unsigned p = 0x40 | (wide ? 8 : 0) | (reg & 8 ? 4 : 0) | (rm & 8 ? 1 : 0);
    if (p != 0x40)
      out.u8(p);
  }
  void modrm(int mod, int reg, int rm) {
    out.u8((mod << 6) | ((reg & 7) << 3) | (rm & 7));
  }
  void memory(int reg, int base, int disp, bool full_disp = false) {
    // mod=00 omits disp8 except for RBP/R13, where it selects RIP.
    bool zero = !full_disp && disp == 0 && (base & 7) != 5;
    bool short_disp = !full_disp && disp >= -128 && disp <= 127;
    modrm(zero ? 0 : short_disp ? 1 : 2, reg, base);
    if ((base & 7) == 4)
      out.u8(0x24);
    if (zero)
      return;
    if (short_disp)
      out.u8(disp);
    else
      out.u32(disp);
  }
  void stack(bool load, int reg, int offset, int base = sp) {
    rex(true, reg, base);
    out.u8(load ? 0x8b : 0x89);
    memory(reg, base, offset);
  }
  void fp_stack(bool load, int reg, int offset, Type t, int base = sp) {
    out.u8(t == F32 ? 0xf3 : 0xf2);
    rex(false, reg, base);
    bytes({0x0f, load ? 0x10u : 0x11u});
    memory(reg, base, offset);
  }
  // Transfer full SIMD values using unaligned memory operands. Only
  // the SSE form also needs an extended base register for block copies.
  // RAX or RSP as their base and only the low six vector registers.
  void vector_memory(bool load, int reg, int base, int offset, int width) {
    if (width == 16) {
      rex(false, reg, base);
      out.u8(0x0f); // MOVUPS
    } else if (width == 32)
      bytes({0xc5, 0xfc}); // VEX.256 VMOVUPS
    else
      bytes({0x62, 0xf1, 0x7c, 0x48}); // EVEX.512 VMOVUPS
    out.u8(load ? 0x10 : 0x11);
    // EVEX disp8 is scaled by the tuple size, not a byte displacement.
    memory(reg, base, offset, width == 64);
  }
  void aggregate(bool load, const Param &p, int base, int offset = 0) {
    for (auto mask = p.lanes; mask; mask &= mask - 1) {
      int reg = std::countr_zero(mask);
      if (p.vector_bytes)
        vector_memory(load, reg, base, offset, p.vector_bytes);
      else
        fp_stack(load, reg, offset, p.element, base);
      offset += p.element_size();
    }
  }
  void move_gp(int to, int from) {
    if (to == from)
      return;
    rex(true, from, to);
    out.u8(0x89);
    modrm(3, from, to);
  }
  const Inst *recipe(int v) const {
    int i = frame.rematerialize[v];
    return i < 0 ? nullptr : &frame.fn.code[i];
  }
  void get(int v, int reg = ax) {
    if (const auto *x = recipe(v)) {
      if (x->op == Const)
        literal(normalize(x->imm, x->type), reg);
      else {
        rex(true, reg, sp);
        out.u8(0x8d); // lea reg,[rsp+object]
        memory(reg, sp, frame.object[v]);
      }
    } else if (frame.registers[v] >= 0)
      move_gp(reg, frame.registers[v]);
    else
      stack(true, reg, frame.value[v]);
  }
  void save(int v, int reg = ax) {
    if (frame.registers[v] >= 0)
      move_gp(frame.registers[v], reg);
    else
      stack(false, reg, frame.value[v]);
  }
  void literal(uint64_t v, int reg = ax) {
    if (v <= UINT32_MAX) {
      rex(false, 0, reg);
      out.u8(0xb8 + (reg & 7));
      out.u32(uint32_t(v));
    } else if (uint64_t(int64_t(int32_t(v))) == v) {
      rex(true, 0, reg);
      out.u8(0xc7);
      modrm(3, 0, reg);
      out.u32(uint32_t(v));
    } else {
      rex(true, 0, reg);
      out.u8(0xb8 + (reg & 7));
      out.u64(v);
    }
  }
  void extend(Type t) {
    switch (t) {
    case Bool:
      bytes({0x48, 0x85, 0xc0, 0x0f, 0x95, 0xc0, 0x0f, 0xb6, 0xc0});
      break;
    case I8:
      bytes({0x48, 0x0f, 0xbe, 0xc0});
      break;
    case U8:
      bytes({0x0f, 0xb6, 0xc0});
      break;
    case I16:
      bytes({0x48, 0x0f, 0xbf, 0xc0});
      break;
    case U16:
      bytes({0x0f, 0xb7, 0xc0});
      break;
    case I32:
      bytes({0x48, 0x63, 0xc0});
      break;
    case U32:
    case F32:
      bytes({0x89, 0xc0});
      break;
    default:
      break;
    }
  }
  struct Address {
    int base;
    int offset;
  };
  void load(Type t, Address addr = {ax, 0}) {
    rex(sign(t) || size(t) == 8, ax, addr.base);
    switch (t) {
    case Bool:
    case U8:
      bytes({0x0f, 0xb6});
      break;
    case I8:
      bytes({0x0f, 0xbe});
      break;
    case U16:
      bytes({0x0f, 0xb7});
      break;
    case I16:
      bytes({0x0f, 0xbf});
      break;
    case I32:
      out.u8(0x63);
      break;
    default:
      out.u8(0x8b);
      break;
    }
    memory(ax, addr.base, addr.offset);
  }
  void atomic_write(const Inst &x) {
    bool compare = x.op == AtomicCompare;
    Type type = types[x.args[1]];
    int width = size(type);
    get(x.args[0], cx);
    get(x.args[1]);
    if (compare) {
      get(x.args[2], dx);
      out.u8(0xf0); // lock cmpxchg [rcx],rdx
    }
    if (width == 2)
      out.u8(0x66);
    if (width == 8)
      out.u8(0x48);
    if (compare) {
      bytes({0x0f, width == 1 ? 0xb0u : 0xb1u});
      modrm(0, dx, cx);
    } else {
      // xchg with a memory operand is implicitly locked.
      out.u8(width == 1 ? 0x86 : 0x87);
      modrm(0, ax, cx);
    }
    if (x.dst) {
      if (type == Bool)
        bytes({0x0f, 0xb6, 0xc0});
      else
        extend(type);
      save(x.dst);
    }
  }
  static bool fits_disp32(uint64_t value) {
    return uint64_t(int64_t(int32_t(value))) == value;
  }
  void store(int v, Address addr) {
    int width = size(types[v]);
    if (auto *def = recipe(v); def && def->op == Const) {
      auto value = normalize(def->imm, def->type);
      // MOV r/m64,imm32 sign-extends. In particular a zero-extended
      // 0xffffffff needs a register even though its low 32 bits fit.
      if (width < 8 || fits_disp32(value)) {
        if (width == 2)
          out.u8(0x66);
        rex(width == 8, 0, addr.base);
        out.u8(width == 1 ? 0xc6 : 0xc7);
        memory(0, addr.base, addr.offset);
        if (width == 1)
          out.u8(uint8_t(value));
        else if (width == 2)
          out.u16(uint16_t(value));
        else
          out.u32(uint32_t(value));
        return;
      }
    }
    int src = frame.registers[v];
    if (src < 0) {
      src = cx;
      get(v, src);
    }
    if (width == 2)
      out.u8(0x66);
    rex(width == 8, src, addr.base);
    out.u8(width == 1 ? 0x88 : 0x89);
    memory(src, addr.base, addr.offset);
  }
  Address address(int v, int offset) {
    if (const auto *x = recipe(v); x && x->op == Alloc) {
      auto disp = int64_t(frame.object[v]) + offset;
      if (disp <= INT32_MAX && disp >= INT32_MIN)
        return {sp, int(disp)};
    }
    if (int reg = frame.registers[v]; reg >= 0)
      return {reg, offset};
    get(v);
    return {ax, offset};
  }
  void access(const Inst &x, int base, int offset = 0) {
    auto addr = address(base, offset);
    if (x.op == Store)
      store(x.args[1], addr);
    else {
      load(x.type, addr);
      save(x.dst);
    }
  }
  bool fold_address(const Inst &x, const Inst &use) {
    // A temporary assigned to RAX has no uses beyond the next
    // instruction. A store might still need its value as well as its
    // address. Keep the add in that case.
    if ((x.op != Add && x.op != Sub) || x.type != Ptr ||
        frame.registers[x.dst] != ax ||
        (use.op != Load && use.op != AtomicLoad && use.op != Store) ||
        use.args[0] != x.dst || (use.op == Store && use.args[1] == x.dst))
      return false;
    auto *delta = recipe(x.args[1]);
    if (!delta || delta->op != Const)
      return false;
    uint64_t offset = normalize(delta->imm, delta->type);
    if (x.op == Sub)
      offset = uint64_t(0) - offset;
    if (!fits_disp32(offset))
      return false;
    note(use);
    access(use, x.args[0], int32_t(offset));
    return true;
  }
  void branch(int label, int cc = -1) {
    if (cc >= 0)
      bytes({0x0f, 0x80u + unsigned(cc)});
    else
      out.u8(0xe9);
    branches.emplace_back(out.pos(), label);
    out.u32(0);
  }
  int next_label(size_t i) const {
    const auto &code = frame.fn.code;
    return i + 1 < code.size() && code[i + 1].op == Label ? code[i + 1].label()
                                                          : 0;
  }
  void conditional(size_t index, int cc) {
    const auto &test = frame.fn.code[index];
    int next = next_label(index);
    if (test.label() == next)
      branch(test.extra, cc ^ 1); // the true path falls through
    else {
      branch(test.label(), cc);
      if (test.extra != next)
        branch(test.extra);
    }
  }
  int skip(int cc) {
    out.u8(cc);
    int p = out.pos();
    out.u8(0);
    return p;
  }
  void here(int p) {
    if (out.pos() - p - 1 > 127)
      fail("internal x64 short jump out of range");
    out.patch(p, out.pos() - p - 1, 1);
  }
  // Access exactly width bytes. The small transfers use RDX and R10, so
  // the byte forms always denote low registers even without a REX prefix.
  void chunk(bool load, int reg, int offset, int width) {
    if (width == 2)
      out.u8(0x66);
    int base = load ? cx : ax;
    rex(width == 8, reg, base);
    out.u8((load ? 0x8a : 0x88) + (width != 1));
    memory(reg, base, offset);
  }
  void fill_value(int value, int width) {
    const auto *def = recipe(value);
    constexpr uint64_t repeat = 0x0101010101010101ull;
    if (def && def->op == Const) {
      uint64_t pattern = uint8_t(def->imm) * repeat;
      if (width == 16 && !pattern) {
        bytes({0x66, 0x0f, 0xef, 0xc0}); // pxor xmm0,xmm0
        return;
      }
      literal(width == 8 ? pattern : uint32_t(pattern), dx);
    } else if (width == 1)
      get(value, dx);
    else {
      get(value, cx);
      literal(width == 8 ? repeat : uint32_t(repeat), dx);
      bytes({0x48, 0x0f, 0xaf, 0xd1}); // imul rdx,rcx
    }
    if (width == 16) {
      bytes({0x66, 0x0f, 0x6e, 0xc2});    // movd xmm0,edx
      bytes({0x66, 0x0f, 0x70, 0xc0, 0}); // pshufd xmm0,xmm0,0
    }
  }
  void copy(const Inst &x) {
    bool load = x.op == Copy;
    int n = int(x.imm);
    int width = n >= 16 ? 16 : int(std::bit_floor(unsigned(n)));
    get(x.args[0]);
    if (load)
      get(x.args[1], cx);
    else
      fill_value(x.args[1], width);

    // Like the VM, snapshot the source before changing the destination.
    // The last chunk may intersect the first but never crosses the end.
    if (n < 16) {
      if (load) {
        chunk(true, dx, 0, width);
        if (n != width)
          chunk(true, 10, n - width, width);
      }
      chunk(false, dx, 0, width);
      if (n != width)
        chunk(false, load ? 10 : dx, n - width, width);
      return;
    }
    if (n <= 64) {
      int count = (n + 15) / 16;
      if (load)
        for (int i = 0; i < count; ++i)
          vector_memory(true, i, cx, std::min(i * 16, n - 16), 16);
      for (int i = 0; i < count; ++i)
        vector_memory(false, load ? i : 0, ax, std::min(i * 16, n - 16), 16);
      return;
    }

    // Walk away from the unconsumed input. Save the last partial block
    // first, including any bytes from the adjacent full block. R11 keeps
    // its output address, RDX the stride, and R10D the full block count.
    int tail = n % 16;
    literal(n / 16, 10);
    if (load) {
      literal(16, dx);
      if (tail) {
        vector_memory(true, 1, cx, n - 16, 16);
        bytes({0x4c, 0x8d}); // lea r11,[rax+n-16]
        memory(11, ax, n - 16);
      }
      bytes({0x48, 0x39, 0xc8}); // cmp rax,rcx
      int forward = skip(0x76);  // jbe
      if (tail) {
        vector_memory(true, 1, cx, 0, 16);
        move_gp(11, ax);
      }
      for (int base : {ax, cx}) {
        bytes({0x48, 0x8d});
        memory(base, base, n - 16);
      }
      bytes({0x48, 0xf7, 0xda}); // neg rdx
      here(forward);
    }
    int loop = out.pos();
    if (load)
      vector_memory(true, 0, cx, 0, 16);
    vector_memory(false, 0, ax, 0, 16);
    if (load)
      bytes({0x48, 0x01, 0xd0, 0x48, 0x01, 0xd1}); // advance both by rdx
    else
      bytes({0x48, 0x83, 0xc0, 16}); // add rax,16
    bytes({0x41, 0xff, 0xca, 0x75}); // dec r10d / jnz
    out.u8(loop - int(out.pos()) - 1);
    if (tail)
      vector_memory(false, load ? 1 : 0, load ? 11 : ax, load ? 0 : tail - 16,
                    16);
  }
  void va_start_cursor(const Inst &x) {
    get(x.args[0], cx);
    auto &in = frame.incoming;
    if (target.os == Target::Windows) {
      bytes({0x48, 0x8d});
      int fixed =
          int(in.args.size()) - int(frame.fn.vector_call.register_result());
      memory(ax, bp, 16 + fixed * 8);
      stack(false, ax, 0, cx);
      return;
    }
    // The register offsets share a little-endian 64-bit word.
    literal((uint64_t(48 + in.fp * 16) << 32) | unsigned(in.gp * 8));
    stack(false, ax, 0, cx);
    bytes({0x48, 0x8d});
    memory(ax, bp, 16 + in.stack);
    stack(false, ax, 8, cx);
    bytes({0x48, 0x8d});
    memory(ax, sp, frame.register_save);
    stack(false, ax, 16, cx);
  }
  void va_next(const Inst &x) {
    get(x.args[0], cx);
    bool win = target.os == Target::Windows;
    int done = 0;
    if (!win) {
      bool fp = floating(x.type);
      int field = fp ? 4 : 0;
      out.u8(0x8b); // mov eax,[rcx+field]
      memory(ax, cx, field);
      out.u8(0x3d); // cmp eax,limit
      out.u32(fp ? 176 : 48);
      int overflow = skip(0x73);
      out.u8(0x83); // add dword ptr [rcx+field],stride
      memory(0, cx, field);
      out.u8(fp ? 16 : 8);
      bytes({0x48, 0x03, 0x41, 0x10}); // add rax,[rcx+16]
      done = skip(0xeb);
      here(overflow);
    }
    stack(true, ax, win ? 0 : 8, cx);
    bytes({0x48, 0x83});
    memory(0, cx, win ? 0 : 8);
    out.u8(8);
    if (done)
      here(done);
    load(x.type);
    save(x.dst);
  }
  void arguments() {
    if (frame.register_save >= 0) {
      if (target.os == Target::Windows) {
        constexpr int gp[] = {1, 2, 8, 9};
        int fixed = int(frame.incoming.args.size()) -
                    int(frame.fn.vector_call.register_result());
        for (int i = fixed; i < 4; ++i)
          stack(false, gp[i], 16 + 8 * i, bp);
      } else {
        constexpr int gp[] = {7, 6, 2, 1, 8, 9};
        for (int i = frame.incoming.gp; i < 6; ++i)
          stack(false, gp[i], frame.register_save + 8 * i);
        for (int i = frame.incoming.fp; i < 8; ++i)
          fp_stack(false, i, frame.register_save + 48 + 16 * i, F64);
      }
    }
    for (auto &x : frame.fn.code)
      if (x.op == Arg) {
        if (frame.registers[x.dst] == ax)
          continue;
        auto &p = frame.incoming.args[x.imm];
        int to = frame.value[x.dst];
        if (p.lanes) {
          // The frame is 16-byte aligned. Round a wide vector's private
          // home up inside the extra space reserved for that parameter.
          bytes({0x48, 0x8d}); // lea rax,[rsp+home+padding]
          memory(ax, sp, p.home + p.padding());
          if (p.padding()) {
            bytes({0x48, 0x83, 0xe0}); // and rax,-alignment
            out.u8(-p.vector_bytes);
          }
          if (x.imm || !frame.fn.vector_call.register_result())
            aggregate(false, p, ax);
          save(x.dst);
        } else if (p.reg == -1) {
          stack(true, ax, 16 + p.stack, bp);
          extend(x.type == Bool ? U8 : x.type);
          save(x.dst);
        } else if (p.fp && x.type == F32) {
          // MOVD clears the upper half for raw GP copies of float arguments.
          out.u8(0x66);
          rex(false, p.reg, ax);
          bytes({0x0f, 0x7e});
          modrm(3, p.reg, ax);
          stack(false, ax, to);
        } else if (p.fp)
          fp_stack(false, p.reg, to, x.type);
        else if (size(x.type) < 8) {
          // Neither ABI passes a scalar integer argument in RAX.
          move_gp(ax, p.reg);
          extend(x.type == Bool ? U8 : x.type);
          save(x.dst);
        } else
          save(x.dst, p.reg);
      }
  }
  void cpuid(const Inst &x) {
    // Both x64 ABIs reserve RBX for the caller. Keep it in a volatile
    // register across CPUID and restore it before writing through the
    // caller's pointer, without disturbing the stack or the unwind info.
    get(x.args[0], 11);
    get(x.args[1], ax);
    get(x.args[2], cx);
    bytes({0x49, 0x89, 0xda}); // mov r10,rbx
    bytes({0x0f, 0xa2});       // cpuid
    bytes({0x49, 0x87, 0xda}); // xchg r10,rbx
    int offset = 0;
    for (int reg : {ax, 10, cx, dx}) {
      rex(false, reg, 11);
      out.u8(0x89);
      memory(reg, 11, offset);
      offset += 4;
    }
  }
  void timestamp(const Inst &x) {
    if (x.args.empty())
      bytes({0x0f, 0x31}); // rdtsc
    else {
      get(x.args[0], 11);
      bytes({0x0f, 0x01, 0xf9}); // rdtscp
      bytes({0x41, 0x89, 0x0b}); // mov [r11],ecx
    }
    bytes({0x48, 0xc1, 0xe2, 0x20}); // shl rdx,32
    bytes({0x48, 0x09, 0xd0});       // or rax,rdx
    save(x.dst);
  }
  void hint(X86HintKind op) {
    switch (op) {
    case X86HintKind::Barrier:
      return;
    case X86HintKind::Nop:
      return bytes({0x90});
    case X86HintKind::Pause:
      return bytes({0xf3, 0x90});
    case X86HintKind::LFence:
      return bytes({0x0f, 0xae, 0xe8});
    case X86HintKind::SFence:
      return bytes({0x0f, 0xae, 0xf8});
    case X86HintKind::MFence:
      return bytes({0x0f, 0xae, 0xf0});
    }
  }
  void direct(const Inst &x, bool jump) {
    if (image.dll_imports.contains(x.symbol)) {
      bytes({0xff, jump ? 0x25u : 0x15u}); // jmp/call [rip + IAT slot]
      out.ref(Pc32, "__imp_" + x.symbol);
    } else {
      out.u8(jump ? 0xe9 : 0xe8);
      out.ref(CallTarget, x.symbol);
    }
    out.u32(0);
  }
  void call(const Inst &x) {
    auto sig = frame.call(x);
    bool win = target.os == Target::Windows;
    static constexpr int win_regs[] = {1, 2, 8, 9};
    bool result = x.vector_call.register_result();
    for (size_t i = result; i < sig.args.size(); ++i) {
      int a = x.args[i + (x.op == Indirect)];
      auto &p = sig.args[i];
      if (p.lanes) {
        get(a);
        aggregate(true, p, ax);
      } else if (p.reg < 0) {
        get(a);
        stack(false, ax, p.stack);
      } else if (p.fp) {
        fp_stack(true, p.reg, frame.value[a], types[a]);
        if (win && x.extra)
          get(a, win_regs[i - result]);
      } else
        get(a, p.reg);
    }
    if (!win && x.extra)
      literal(sig.fp);
    if (x.op == Call)
      direct(x, false);
    else {
      get(x.args[0], 11);
      bytes({0x41, 0xff, 0xd3});
    }
    if (result) {
      get(x.args[x.op == Indirect]);
      aggregate(false, sig.args[0], ax);
      if (x.dst)
        save(x.dst);
    } else if (floating(x.type))
      fp_stack(false, 0, frame.value[x.dst], x.type);
    else if (x.dst) {
      extend(x.type == Bool ? U8 : x.type);
      save(x.dst);
    }
  }
  void fp_op(Op op, Type t) {
    if (comparison(op)) {
      if (t == F64)
        out.u8(0x66);
      bytes({0x0f, 0x2e, 0xc1}); // unordered sets ZF, PF and CF
      constexpr unsigned cc[] = {4, 5, 2, 6, 7, 3};
      bytes({0x0f, 0x90 + cc[op - Eq], 0xc0});
      if (op <= Le) {
        bytes({0x0f, op == Ne ? 0x9au : 0x9bu, 0xc1, op == Ne ? 0x08u : 0x20u,
               0xc8});
      }
      bytes({0x0f, 0xb6, 0xc0});
      return;
    }
    constexpr unsigned ins[] = {0x58, 0x5c, 0x59, 0x5e};
    bytes({t == F32 ? 0xf3u : 0xf2u, 0x0f, ins[op - Add], 0xc1});
  }
  void cast(const Inst &x) {
    int a = x.args[0];
    Type from = types[a], to = x.type;
    if (floating(from)) {
      fp_stack(true, 0, frame.value[a], from);
      unsigned prefix = from == F32 ? 0xf3 : 0xf2;
      if (floating(to)) {
        if (from != to)
          bytes({prefix, 0x0f, 0x5a, 0xc0});
      } else if (to == Bool) {
        bytes({0x0f, 0x57, 0xc9}); // xorps xmm1,xmm1
        fp_op(Ne, from);
      } else {
        if (to == U64 || to == Ptr) {
          literal(from == F32 ? 0x5f000000ull : 0x43e0000000000000ull, cx);
          bytes({0x66, 0x48, 0x0f, 0x6e, 0xc9});
          if (from == F64)
            out.u8(0x66);
          bytes({0x0f, 0x2e, 0xc1});
          int below = skip(0x72);
          bytes({prefix, 0x0f, 0x5c, 0xc1, prefix, 0x48, 0x0f, 0x2c, 0xc0, 0x48,
                 0x0f, 0xba, 0xe8, 63});
          int done = skip(0xeb);
          here(below);
          bytes({prefix, 0x48, 0x0f, 0x2c, 0xc0});
          here(done);
        } else
          bytes({prefix, 0x48, 0x0f, 0x2c, 0xc0});
        extend(to);
      }
    } else {
      get(a);
      if (!floating(to))
        extend(to);
      else {
        unsigned prefix = to == F32 ? 0xf3 : 0xf2;
        if (from == U64 || from == Ptr) {
          bytes({0x48, 0x85, 0xc0});
          int small = skip(0x79);
          bytes({0x48, 0x89, 0xc1, 0x48,   0xd1, 0xe8,   0x83,
                 0xe1, 1,    0x48, 0x09,   0xc8, prefix, 0x48,
                 0x0f, 0x2a, 0xc0, prefix, 0x0f, 0x58,   0xc0});
          int done = skip(0xeb);
          here(small);
          bytes({prefix, 0x48, 0x0f, 0x2a, 0xc0});
          here(done);
        } else
          bytes({prefix, 0x48, 0x0f, 0x2a, 0xc0});
      }
    }
    if (floating(to))
      fp_stack(false, 0, frame.value[x.dst], to);
    else
      save(x.dst);
  }
  // Baseline x86-64 has no POPCNT requirement. Reduce pairs of bits
  // to nibble counts, then byte counts and finally a horizontal sum.
  void population() {
    auto shifted = [&](unsigned n) {
      bytes({0x48, 0x89, 0xc1, 0x48, 0xc1, 0xe9, n}); // rcx = rax >> n
    };
    shifted(1);
    literal(UINT64_MAX / 3, dx);
    bytes({0x48, 0x21, 0xd1, 0x48, 0x29, 0xc8}); // rax -= rcx & rdx
    shifted(2);
    literal(UINT64_MAX / 5, dx);
    bytes({0x48, 0x21, 0xd0, 0x48, 0x21, 0xd1, 0x48, 0x01, 0xc8});
    shifted(4);
    bytes({0x48, 0x01, 0xc8});
    literal(UINT64_MAX / 17, dx);
    bytes({0x48, 0x21, 0xd0});
    literal(UINT64_MAX / 255, dx);
    bytes({0x48, 0x0f, 0xaf, 0xc2, 0x48, 0xc1, 0xe8, 56});
  }
  // Group 1 immediate operations share their extension field with the
  // high bits of the corresponding register-to-register opcode.
  static int group(Op op) {
    switch (op) {
    case Add:
      return 0;
    case BitOr:
      return 1;
    case BitAnd:
      return 4;
    case Sub:
      return 5;
    case BitXor:
      return 6;
    default:
      return 7; // CMP
    }
  }
  static unsigned condition(Op op, Type t) {
    constexpr unsigned sc[] = {4, 5, 12, 14, 15, 13}, uc[] = {4, 5, 2, 6, 7, 3};
    return (sign(t) ? sc : uc)[op - Eq];
  }
  // The left operand is in RAX. Comparisons leave their result in flags.
  void integer_binary(Op op, Type t, int right) {
    const auto *def = recipe(right);
    bool constant = def && def->op == Const;
    auto value = constant ? normalize(def->imm, def->type) : uint64_t(0);
    if (op == Shl || op == Shr) {
      int ext = op == Shl ? 4 : sign(t) ? 7 : 5;
      if (!constant)
        get(right, cx);
      bytes({0x48, constant ? 0xc1u : 0xd3u});
      modrm(3, ext, ax);
      if (constant)
        out.u8(uint8_t(value));
      return;
    }
    if (constant && !value && comparison(op)) {
      bytes({0x48, 0x85, 0xc0}); // test rax,rax
      return;
    }
    // Both short and long immediates are sign-extended. In particular,
    // 0xffffffffu and -1 are different operands of a 64-bit comparison.
    if (constant && op != Div && op != Mod && fits_disp32(value)) {
      bool small = uint64_t(int64_t(int8_t(value))) == value;
      out.u8(0x48);
      if (op == Mul) {
        out.u8(small ? 0x6b : 0x69);
        modrm(3, ax, ax);
      } else {
        out.u8(small ? 0x83 : 0x81);
        modrm(3, group(op), ax);
      }
      if (small)
        out.u8(uint8_t(value));
      else
        out.u32(uint32_t(value));
      return;
    }
    int src = frame.registers[right];
    if (src < 0) {
      src = cx;
      get(right, src);
    }
    if (op == Div || op == Mod) {
      if (sign(t))
        bytes({0x48, 0x99}); // cqo
      else
        bytes({0x31, 0xd2}); // xor edx,edx
      rex(true, 0, src);
      out.u8(0xf7);
      modrm(3, sign(t) ? 7 : 6, src);
      if (op == Mod)
        move_gp(ax, dx);
    } else if (op == Mul) {
      rex(true, ax, src);
      bytes({0x0f, 0xaf});
      modrm(3, ax, src);
    } else {
      rex(true, src, ax);
      out.u8(8 * group(op) + 1);
      modrm(3, src, ax);
    }
  }
  void arithmetic(const Inst &x) {
    int a = x.args[0];
    Type t = types[a];
    if (x.op == Sqrt) {
      fp_stack(true, 0, frame.value[a], t);
      bytes({t == F32 ? 0xf3u : 0xf2u, 0x0f, 0x51, 0xc0});
      fp_stack(false, 0, frame.value[x.dst], t);
      return;
    }
    if (floating(t) && binary(x.op)) {
      fp_stack(true, 0, frame.value[a], t);
      fp_stack(true, 1, frame.value[x.args[1]], t);
      fp_op(x.op, t);
      if (comparison(x.op))
        save(x.dst);
      else
        fp_stack(false, 0, frame.value[x.dst], t);
      return;
    }
    get(a);
    switch (x.op) {
    case Neg:
      if (floating(t))
        bytes({0x48, 0x0f, 0xba, 0xf8, t == F32 ? 31u : 63u});
      else
        bytes({0x48, 0xf7, 0xd8});
      break;
    case Clz:
    case Ctz: {
      // BSF and BSR set ZF on zero and leave the destination undefined.
      // MOV preserves ZF. Select the full operand width in that case.
      unsigned width = 8 * size(t);
      bytes({0x48, 0x0f, x.op == Clz ? 0xbdu : 0xbcu, 0xc0});
      literal(x.op == Clz ? 2 * width - 1 : width, cx);
      bytes({0x0f, 0x44, 0xc1}); // cmovz eax,ecx
      if (x.op == Clz)
        bytes({0x83, 0xf0, width - 1}); // reverse index from the high bit
      break;
    }
    case Popcount:
      population();
      break;
    case Not:
      bytes({0x48, 0xf7, 0xd0});
      break;
    default:
      integer_binary(x.op, t, x.args[1]);
      if (comparison(x.op))
        bytes({0x0f, 0x90 + condition(x.op, t), 0xc0, 0x0f, 0xb6, 0xc0});
      break;
    }
    if (!comparison(x.op))
      extend(t);
    save(x.dst);
  }
  void jump_context(const Inst &x) {
    bool restore = x.op == RestoreContext;
    get(x.args[0], cx);
    if (restore) {
      get(x.args[1]);
      bytes({0x85, 0xc0, 0x75, 0x05}); // test eax,eax / jne nonzero
      literal(1);
      extend(I32);
    }
    // Keep the slot at offset 16 for the continuation address. RSP is
    // changed last on restore so all temporaries remain addressable.
    stack(restore, bp, 8, cx);
    int offset = 24;
    for (int reg : {3, 12, 13, 14, 15}) {
      stack(restore, reg, offset, cx);
      offset += 8;
    }
    if (target.os == Target::Windows) {
      for (int reg : {6, 7}) {
        stack(restore, reg, offset, cx);
        offset += 8;
      }
      for (int reg = 6; reg <= 15; ++reg) {
        out.u8(0xf3);
        rex(false, reg, cx);
        bytes({0x0f, restore ? 0x6fu : 0x7fu}); // movdqu
        memory(reg, cx, offset);
        offset += 16;
      }
    }
    stack(restore, sp, 0, cx);
    if (restore) {
      bytes({0xff, 0x61, 0x10}); // jmp qword ptr [rcx+16]
      return;
    }
    bytes({0x48, 0x8d, 0x05}); // lea rax,[rip+continuation]
    auto patch = out.pos();
    out.u32(0);
    stack(false, ax, 16, cx);
    bytes({0x31, 0xc0}); // xor eax,eax
    out.patch(patch, out.pos() - patch - 4);
    save(x.dst);
  }
  void probe_stack() {
    // Probe down to the last byte of the allocation without changing
    // RSP. The unwinder must see only the saved RBP at every probe.
    bytes({0x49, 0x89, 0xe2}); // mov r10,rsp
    bytes({0x4c, 0x8d});
    memory(11, sp, -frame.bytes); // lea r11,[rsp-size]
    auto loop = out.pos();
    bytes({0x49, 0x81, 0xea, 0, 0x10, 0, 0}); // sub r10,4096
    bytes({0x4d, 0x39, 0xda});                // cmp r10,r11
    int last = skip(0x76);                    // jbe
    bytes({0x41, 0x85, 0x02, 0xeb});          // test [r10],eax; jmp
    out.u8(loop - out.pos() - 1);
    here(last);
    bytes({0x41, 0x85, 0x03}); // test [r11],eax
  }
  void adjust_stack(bool release) {
    if (!frame.bytes)
      return;
    bool small = target.os == Target::Windows && frame.bytes < 128;
    bytes({0x48, small ? 0x83u : 0x81u, release ? 0xc4u : 0xecu});
    if (small)
      out.u8(uint8_t(frame.bytes));
    else
      out.u32(frame.bytes);
  }
  void run() {
    if (auto &x = frame.fn.code.front(); x.op == AdjustThis) {
      // No prologue or new home area. RCX holds the receiver unless a
      // hidden result precedes it. Leave all other registers and stack
      // arguments exactly as the caller supplied them.
      note(x);
      int receiver = frame.incoming.args[x.extra].reg;
      bytes({0x48, 0x8d}); // lea receiver, [receiver+displacement]
      memory(receiver, receiver, int(x.imm));
      direct(x, true);
      return;
    }
    auto start = out.pos();
    bytes({0x55, 0x48, 0x89, 0xe5}); // push rbp; mov rbp,rsp
    X64Unwind unwind{};
    unwind.saved_gp = frame.saved_gp;
    for (unsigned j = 0; j < frame.saved_gp; ++j) {
      int reg = x64_preserved[j];
      rex(false, 0, reg);
      out.u8(0x50 + (reg & 7));
      unwind.after_push[j] = uint8_t(out.pos() - start);
    }
    if (target.os == Target::Windows && frame.bytes >= 4096)
      probe_stack();
    adjust_stack(false);
    if (target.os == Target::Windows) {
      unwind.prolog = out.pos() - start;
      unwind.allocation = uint32_t(frame.bytes);
      image.unwind[start] = unwind;
    }
    arguments();
    const auto &code = frame.fn.code;
    for (size_t i = 0; i < code.size(); ++i) {
      const auto &x = code[i];
      note(x);
      if (x.dst && recipe(x.dst))
        continue;
      if (i + 1 < code.size() && fold_address(x, code[i + 1])) {
        ++i;
        continue;
      }
      // A scratch RAX home means the adjacent instruction is the only
      // consumer. Branch directly on the integer comparison's flags.
      if (comparison(x.op) && !floating(types[x.args[0]]) &&
          frame.registers[x.dst] == ax && i + 1 < code.size() &&
          code[i + 1].op == Branch && code[i + 1].args[0] == x.dst) {
        get(x.args[0]);
        Type t = types[x.args[0]];
        integer_binary(x.op, t, x.args[1]);
        ++i;
        note(code[i]);
        conditional(i, condition(x.op, t));
        continue;
      }
      switch (x.op) {
      case Nop:
      case Arg:
        break;
      case Label:
        labels[x.label()] = out.pos();
        break;
      case Const:
        literal(normalize(x.imm, x.type));
        save(x.dst);
        break;
      case X86Cpuid:
        cpuid(x);
        break;
      case X86Timestamp:
        timestamp(x);
        break;
      case X86Hint:
        hint(X86HintKind(x.imm));
        break;
      case FrameAddress:
        bytes({0x48, 0x89, 0xe8}); // mov rax,rbp
        save(x.dst);
        break;
      case Alloc: {
        int offset = frame.object[x.dst] + (x.extra > 16 ? x.extra - 16 : 0);
        bytes({0x48, 0x8d});
        memory(ax, sp, offset);
        if (x.extra > 16) {
          bytes({0x48, 0x81, 0xe0});
          out.u32(uint32_t(~uint32_t(x.extra - 1)));
        }
        save(x.dst);
        break;
      }
      case ThreadAddr:
      case Addr:
        if (x.op == Addr && image.dll_imports.contains(x.symbol)) {
          bytes({0x48, 0x8b, 0x05}); // mov rax,[rip + IAT slot]
          out.ref(Pc32, "__imp_" + x.symbol);
        } else if (x.op == Addr) {
          bytes({0x48, 0x8d, 0x05});
          out.ref(Pc32, x.symbol);
        } else if (target.os == Target::Windows) {
          bytes({0x8b, 0x05}); // mov eax,[rip+_tls_index]
          out.ref(Pc32, "_tls_index");
          out.u32(0);
          bytes({0x65, 0x48, 0x8b, 0x0c, 0x25}); // mov rcx,gs:[0x58]
          out.u32(0x58);
          bytes({0x48, 0x8b, 0x04, 0xc1}); // mov rax,[rcx+rax*8]
          bytes({0x48, 0x8d, 0x80});       // lea rax,[rax+secrel]
          out.ref(SectionOff32, x.symbol);
        } else {
          bytes({0x64, 0x48, 0x8b, 0x04, 0x25}); // mov rax,fs:[0]
          out.u32(0);
          bytes({0x48, 0x8d, 0x80}); // lea rax,[rax+tpoff]
          out.ref(ThreadOff32, x.symbol);
        }
        out.u32(0);
        if (x.imm) {
          literal(x.imm, cx);
          bytes({0x48, 0x01, 0xc8});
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
      case AtomicStore:
      case AtomicExchange:
      case AtomicCompare:
        atomic_write(x);
        break;
      case SaveContext:
      case RestoreContext:
        jump_context(x);
        break;
      case FenvGet:
        // stmxcsr stores just the low four bytes of a CFIR image.
        literal(0);
        save(x.dst);
        bytes({0x0f, 0xae});
        memory(3, sp, frame.value[x.dst]);
        break;
      case FenvSet:
        bytes({0x0f, 0xae});
        memory(2, sp, frame.value[x.args[0]]); // ldmxcsr
        break;
      case AtomicFence:
        bytes({0x0f, 0xae, 0xf0});
        break;
      case AtomicLoad:
      case Load:
      case Store:
        access(x, x.args[0]);
        break;
      case Copy:
      case Fill:
        copy(x);
        break;
      case Jump:
        if (x.label() != next_label(i))
          branch(x.label());
        break;
      case Branch:
        get(x.args[0]);
        bytes({0x48, 0x85, 0xc0});
        conditional(i, 5); // JNE
        break;
      case Breakpoint:
        out.u8(0xcc); // int3
        break;
      case Trap:
        if (x.args.empty())
          bytes({0x0f, 0x0b}); // ud2
        else {
          get(x.args[0], cx);
          bytes({0xcd, 0x29}); // Windows __fastfail, code in ECX
        }
        break;
      case Ret:
        if (!x.args.empty()) {
          Type t = types[x.args[0]];
          if (frame.fn.vector_call.register_result()) {
            get(x.args[0]);
            aggregate(true, frame.incoming.args[0], ax);
          } else if (floating(t))
            fp_stack(true, 0, frame.value[x.args[0]], t);
          else
            get(x.args[0]);
        }
        if (target.os == Target::Windows || frame.saved_gp) {
          // RtlVirtualUnwind recognizes add/pop/ret, but not leave.
          adjust_stack(true);
          for (unsigned j = frame.saved_gp; j; --j) {
            int reg = x64_preserved[j - 1];
            rex(false, 0, reg);
            out.u8(0x58 + (reg & 7));
          }
          bytes({0x5d, 0xc3});
        } else
          bytes({0xc9, 0xc3});
        break;
      case Cast:
        cast(x);
        break;
      case Call:
      case Indirect:
        call(x);
        break;
      default:
        arithmetic(x);
      }
    }
    for (auto [offset, label] : branches)
      out.patch(offset, labels.at(label) - offset - 4);
  }
};
} // namespace
void x64(Image &im, const Function &f) { X64(im, f).run(); }
} // namespace cf::backend
