#include "backend/backend.hpp"
#include <algorithm>
#include <climits>
#include <unordered_set>

namespace cf::backend {
using namespace ir;

uint32_t Bytes::pos() const {
  if (data.size() > INT_MAX)
    fail("object exceeds the 2 GiB limit");
  return uint32_t(data.size());
}
void Bytes::fixed(string_view s, size_t width) {
  if (s.size() > width)
    fail("object field too long");
  data += s;
  pad(width - s.size());
}
void Bytes::patch(size_t offset, uint64_t value, int n) {
  for (int i = 0; i < n; ++i)
    data.at(offset + i) = char(value >> (i * 8));
}
void Image::finish() {
  std::unordered_set<string> names;
  for (auto &s : symbols)
    if (!names.insert(s.name).second)
      fail("duplicate machine symbol '" + s.name + "'");
  // A Darwin import has no link-time address in the image. Resolve its
  // address through a GOT slot. The ARM64 Addr sequence always uses x9.
  if (target.os == Target::Darwin) {
    auto &text = seg[Text];
    for (auto &ref : text.refs)
      if (!names.contains(ref.symbol)) {
        if (ref.kind == Page)
          ref.kind = GotPage;
        else if (ref.kind == PageOff) {
          ref.kind = GotPageOff;
          text.patch(ref.offset, 0xf9400129); // ldr x9,[x9,#pageoff]
        }
      }
  }
  for (auto &s : seg)
    for (auto &ref : s.refs)
      if (names.insert(ref.symbol).second)
        symbols.push_back({ref.symbol, Undefined});
  std::stable_sort(symbols.begin(), symbols.end(), [](auto &a, auto &b) {
    auto order = [](auto &s) {
      return s.local ? 0 : s.section != Undefined ? 1 : 2;
    };
    return order(a) < order(b);
  });
}
string Image::object() const {
  if (target.os == Target::Linux)
    return elf(*this);
  if (target.os == Target::Darwin)
    return macho(*this);
  return coff(*this);
}

Signature::Signature(Target t, const vector<Type> &params, int variadic) {
  bool win = t.os == Target::Windows;
  bool apple = t.os == Target::Darwin;
  bool x86 = t.arch == Target::X64;
  bool risc = t.arch == Target::RV64;
  constexpr int sysv_gp[] = {7, 6, 2, 1, 8, 9};
  constexpr int win_gp[] = {1, 2, 8, 9};
  if (win && x86)
    stack = 32;
  for (int i = 0; i < int(params.size()); ++i) {
    Type type = params[i];
    bool unnamed = variadic && i >= variadic - 1;
    auto &p = args.emplace_back();
    bool use_fp =
        floating(type) && !(risc && unnamed) && !(win && !x86 && variadic);
    if (x86 && win) {
      if (i < 4) {
        p.fp = use_fp;
        p.reg = use_fp ? i : win_gp[i];
      }
    } else if (!(apple && unnamed)) {
      if (use_fp && fp < 8) {
        p.reg = fp++ + (risc ? 10 : 0);
        p.fp = true;
      } else if ((!use_fp || risc) && gp < (x86 ? 6 : 8)) {
        p.reg = x86 ? sysv_gp[gp] : gp + (risc ? 10 : 0);
        ++gp;
      }
    }
    if (p.reg == -1) {
      if (apple && !unnamed)
        p.width = size(type);
      stack = align_up(stack, p.width);
      p.stack = stack;
      stack += p.width;
    }
  }
}
Signature Frame::call(const Inst &x) const {
  vector<Type> params;
  for (size_t i = x.op == Indirect; i < x.args.size(); ++i)
    params.push_back(types[x.args[i]]);
  return Signature(target, params, x.extra);
}
Frame::Frame(const Function &f, Target t)
    : fn(f), target(t),
      incoming(t, f.params, f.variadic ? int(f.params.size()) + 1 : 0),
      types(f.types()), value(types.size(), -1), object(types.size(), -1) {
  for (auto &x : f.code)
    if (x.op == Call || x.op == Indirect)
      bytes = std::max(bytes, call(x).stack);
  bytes = align_up(bytes, 16);
  if (std::ranges::any_of(f.code,
                          [](const Inst &x) { return x.op == VaStart; })) {
    // On SysV and AAPCS64 the va_list has separate register cursors.
    // RISC-V and Windows ARM64 instead splice the GP argument registers
    // directly in front of the caller's unnamed stack arguments.
    register_save = bytes;
    if (t.arch == Target::RV64 ||
        (t.arch == Target::ARM64 && t.os == Target::Windows))
      incoming_save = 64;
    else if (t.os == Target::Linux)
      bytes += t.arch == Target::X64 ? 176 : 192;
  }
  for (auto &x : f.code)
    if (x.op == Alloc) {
      bytes = align_up(bytes, x.extra);
      object[x.dst] = bytes;
      bytes += int(x.imm);
    }
  bytes = align_up(bytes, 8);
  // Keep incoming arguments and values crossing a block boundary in dedicated
  // slots. Recycle block-local temporaries only after their last read.
  Graph g(f);
  vector<int> last(types.size(), -1), home(types.size(), -1);
  for (int i = 0; i < int(f.code.size()); ++i) {
    auto &x = f.code[i];
    if (x.dst)
      home[x.dst] = g.which[i];
    for (auto a : x.args)
      last[a] = i;
  }
  vector<bool> permanent(types.size());
  for (int i = 0; i < int(f.code.size()); ++i) {
    auto &x = f.code[i];
    if (x.op == Arg)
      permanent[x.dst] = true;
    for (auto a : x.args)
      if (home[a] != g.which[i])
        permanent[a] = true;
  }
  auto reserve = [&]() {
    int n = bytes;
    bytes += 8;
    return n;
  };
  for (size_t i = 1; i < types.size(); ++i)
    if (permanent[i])
      value[i] = reserve();
  vector<int> pool;
  for (int i = 0; i < int(f.code.size()); ++i) {
    auto &x = f.code[i];
    for (auto a : x.args)
      if (last[a] == i && !permanent[a]) {
        pool.push_back(value[a]);
        last[a] = -1;
      }
    if (x.dst && !permanent[x.dst]) {
      if (pool.empty())
        value[x.dst] = reserve();
      else {
        value[x.dst] = pool.back();
        pool.pop_back();
      }
      if (last[x.dst] == -1)
        pool.push_back(value[x.dst]);
    }
  }
  bytes = align_up(bytes, 16);
}
void Encoder::note(const Inst &x) {
  if (!image.listing)
    return;
  string text = x.dst ? "%" + to_string(x.dst) + " = " : "";
  text += ir::name(x.op);
  if (x.type)
    text += " " + string(ir::name(x.type));
  if (!x.symbol.empty())
    text += " " + x.symbol;
  for (int a : x.args)
    text += " %" + to_string(a);
  if (x.imm || x.op == Const || x.op == Arg)
    text += " " + to_string(x.imm);
  if (x.extra)
    text += " " + to_string(x.extra);
  out.notes[out.pos()] += text + " ";
}
Image generate(const Module &m, bool listing) {
  m.verify();
  Image im{m.target};
  im.listing = listing;
  for (auto &d : m.data) {
    auto k = d.readonly ? RoData : Writable;
    auto &s = im.seg[k];
    s.align(d.align);
    im.symbols.push_back(
        {d.name, k, s.pos(), uint32_t(d.bytes.size()), d.local, d.weak});
    for (auto &r : d.fixups)
      s.refs.push_back(
          {s.pos() + uint32_t(r.offset), Absolute, r.symbol, r.addend});
    s.data += d.bytes;
  }
  for (auto &f : m.functions) {
    if (f.startup) {
      auto &table = im.seg[f.startup == 1 ? InitArray : FiniArray];
      table.ref(Absolute, f.name);
      table.u64(0);
    }
    auto &code = im.seg[Text];
    code.align(16);
    auto start = code.pos();
    switch (m.target.arch) {
    case Target::VM:
      fail("a VM image has no native instruction encoding");
    case Target::X64:
      x64(im, f);
      break;
    case Target::ARM64:
      arm64(im, f);
      break;
    case Target::RV64:
      rv64(im, f);
      break;
    }
    im.symbols.push_back(
        {f.name, Text, start, code.pos() - start, f.local, f.weak});
  }
  im.finish();
  return im;
}
namespace {
// Keep the architecture-specific entry stub tiny. The portable part of the
// freestanding CRT is built with the same CFIR encoders as the user program.
Module dispatch(Target t) {
  Module m;
  m.target = t;
  auto &f = m.functions.emplace_back();
  f.name = ".Lcf.start";
  f.local = true;
  f.result = I32;
  f.params = {I32, Ptr, Ptr};
  Builder b{f};
  int argc = b.emit(Arg, I32, {}, 0), argv = b.emit(Arg, Ptr, {}, 1),
      env = b.emit(Arg, Ptr, {}, 2);
  auto walk = [&](bool reverse) {
    string prefix = reverse ? "__fini_array_" : "__init_array_";
    int start =
        b.emit(Addr, Ptr, {}, 0, 0, prefix + (reverse ? "end" : "start"));
    int end = b.emit(Addr, Ptr, {}, 0, 0, prefix + (reverse ? "start" : "end"));
    int slot = b.alloc(8, 8);
    b.emit(Store, Void, {slot, start});
    int test = b.label(), next = b.label(), done = b.label();
    b.mark(test);
    int pos = b.emit(Load, Ptr, {slot});
    b.branch(b.emit(Ne, Bool, {pos, end}), next, done);
    b.mark(next);
    int adj = b.emit(Add, Ptr, {pos, b.literal(reverse ? -8 : 8, I64)});
    int hook = b.emit(Load, Ptr, {reverse ? adj : pos});
    b.emit(Store, Void, {slot, adj});
    b.emit(Indirect, Void, {hook});
    b.jump(test);
    b.mark(done);
  };
  walk(false);
  int status = b.emit(Call, I32, {argc, argv, env}, 0, 0, "main");
  walk(true);
  b.emit(Ret, Void, {status});
  return m;
}
} // namespace
Image startup(Target t) {
  Image im = generate(dispatch(t));
  auto &code = im.seg[Text];
  code.align(16);
  auto entry = code.pos();
  if (t.os != Target::Linux)
    fail("Linux startup requested for non-Linux target");
  // On Linux the initial stack contains argc, argv, the null sentinel and envp.
  // Terminate via exit_group, so this tiny CRT needs no libc or dynamic loader.
  if (t.arch == Target::X64) {
    code.data += unhex("488b3c24488d742408488d54fc10e8");
    code.ref(CallTarget, ".Lcf.start");
    code.u32(0);
    code.data += unhex("89c7b8e70000000f050f0b");
  } else if (t.arch == Target::ARM64) {
    code.u32(0xf94003e0); // ldr x0,[sp]
    code.u32(0x910023e1); // add x1,sp,#8
    code.u32(0x8b000c22); // add x2,x1,x0,lsl #3
    code.u32(0x91002042);
    code.ref(CallTarget, ".Lcf.start");
    code.u32(0x94000000);
    code.u32(0xd2800bc8); // mov x8,#94
    code.u32(0xd4000001);
    code.u32(0xd4200000);
  } else {
    code.u32(0x00013503); // ld a0,0(sp)
    code.u32(0x00810593);
    code.u32(0x00351613);
    code.u32(0x00b60633);
    code.u32(0x00860613);
    code.ref(CallTarget, ".Lcf.start");
    code.u32(0x00000097);
    code.u32(0x000080e7);
    code.u32(0x05e00893);
    code.u32(0x00000073);
    code.u32(0x00100073);
  }
  im.symbols.push_back({"_start", Text, entry, code.pos() - entry});
  im.finish();
  return im;
}
} // namespace cf::backend
