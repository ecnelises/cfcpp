#include "backend/backend.hpp"
#include <algorithm>
#include <bit>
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

Signature::Signature(Target t, const vector<Type> &params, int variadic,
                     const VectorCall &cc) {
  bool win = t.os == Target::Windows;
  bool apple = t.os == Target::Darwin;
  bool x86 = t.arch == Target::X64;
  bool risc = t.arch == Target::RV64;
  constexpr int sysv_gp[] = {7, 6, 2, 1, 8, 9};
  constexpr int win_gp[] = {1, 2, 8, 9};
  if (win && x86)
    stack = 32;
  // The CFIR destination of a register result has no machine argument
  // position. A real hidden return buffer, in contrast, occupies a slot.
  int first = cc.register_result();
  args.resize(first);
  unsigned available = 0x3f;
  for (int i = 0; i < int(params.size()) - first; ++i) {
    Type type = params[i + first];
    bool unnamed = variadic && i >= variadic - 1;
    auto &p = args.emplace_back();
    bool use_fp =
        floating(type) && !(risc && unnamed) && !(win && !x86 && variadic);
    if (x86 && win) {
      if (i < 4 || (cc.extended() && use_fp && i < 6)) {
        if (use_fp)
          available &= ~(1u << i);
        p.fp = use_fp;
        p.reg = use_fp ? i : win_gp[i];
        // XMM4 and XMM5 extend the positional register window. A later
        // stack argument still uses its original slot, including any
        // gaps left by arguments that were delivered in registers.
        if (i >= 4)
          stack += 8;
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
      stack = int(align_up(stack, p.width));
      p.stack = stack;
      stack += p.width;
    }
  }
  // Direct SIMD arguments, like floating-point arguments, have positional
  // registers. Arguments outside the first six stay indirect even if
  // there are unused registers below that window.
  for (const auto &h : cc.aggregates())
    if (h.positional && h.parameter - first < 6) {
      auto &p = args[h.parameter];
      p.vector_bytes = h.vector_bytes;
      p.lanes = 1u << (h.parameter - first);
      available &= ~p.lanes;
    }
  // HVAs are allocated left to right only after positional registers.
  // An aggregate either fits in full or uses its original pointer slot.
  // A later, smaller aggregate can still use the remaining lanes.
  for (auto &h : cc.aggregates()) {
    if (h.positional)
      continue;
    auto &p = args[h.parameter];
    p.element = h.element;
    p.vector_bytes = h.vector_bytes;
    if (h.result)
      p.lanes = (1u << h.count) - 1;
    else if (std::popcount(available) >= h.count) {
      for (int k = 0; k < h.count; ++k) {
        unsigned bit = 1u << std::countr_zero(available);
        p.lanes |= bit;
        available ^= bit;
      }
    }
  }
}
Signature Frame::call(const Inst &x) const {
  vector<Type> params;
  for (size_t i = x.op == Indirect; i < x.args.size(); ++i)
    params.push_back(types[x.args[i]]);
  return Signature(target, params, x.extra, x.vector_call);
}
Frame::Frame(const Function &f, Target t)
    : fn(f), target(t),
      incoming(t, f.params, f.variadic ? int(f.params.size()) + 1 : 0,
               f.vector_call),
      types(f.types()), value(types.size(), -1), object(types.size(), -1) {
  // Module::verify bounds allocations, alignment padding and value slots
  // together to half the signed displacement range.
  for (auto &x : f.code)
    if (x.op == Call || x.op == Indirect)
      bytes = std::max(bytes, call(x).stack);
  bytes = int(align_up(bytes, 16));
  for (auto &p : incoming.args)
    if (p.lanes) {
      p.home = bytes;
      bytes += int(align_up(std::popcount(p.lanes) * p.element_size(), 16)) +
               p.padding();
    }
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
      if (x.extra > 16) {
        bytes = int(align_up(bytes, 16));
        object[x.dst] = bytes;
        bytes += int(x.imm) + x.extra - 16;
      } else {
        bytes = int(align_up(bytes, x.extra));
        object[x.dst] = bytes;
        bytes += int(x.imm);
      }
    }
  bytes = int(align_up(bytes, 8));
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
  if (t.arch == Target::X64)
    assign_x64(last, permanent);
  auto stack_home = [&](int v) {
    return registers.empty() || (registers[v] < 0 && rematerialize[v] < 0);
  };
  auto reserve = [&]() {
    int n = bytes;
    bytes += 8;
    return n;
  };
  for (size_t i = 1; i < types.size(); ++i)
    if (permanent[i] && stack_home(int(i)))
      value[i] = reserve();
  vector<int> pool;
  for (int i = 0; i < int(f.code.size()); ++i) {
    auto &x = f.code[i];
    for (auto a : x.args)
      if (last[a] == i && !permanent[a] && stack_home(a)) {
        pool.push_back(value[a]);
        last[a] = -1;
      }
    if (x.dst && !permanent[x.dst] && stack_home(x.dst)) {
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
  // x64 pushes saved registers below RBP, outside the fixed allocation.
  // Preserve the 16-byte call boundary, including an odd push count.
  int pushed = 8 * saved_gp;
  bytes = int(align_up(bytes + pushed, 16)) - pushed;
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
namespace {
// VCRuntime supplies the directory, template boundaries and TLS index.
// Put our process-detach marker before the SDK's XLC/XLD callbacks.
// The loader only follows the directory, so retain the slot through /OPT:REF.
void windows_sdk_tls(Image &im) {
  auto &slot = im.seg[ThreadCallbacks];
  im.symbols.push_back(
      {"__cf_tls_hook", ThreadCallbacks, slot.pos(), 8, false, true});
  slot.ref(Absolute, "__cf_tls_sdk_callback");
  slot.u64(0);
  im.directives += " /INCLUDE:_tls_used /INCLUDE:__cf_tls_hook";
}
// The PE loader locates this directory by its reserved symbol. Contributions
// from different units share one index and one pair of template boundaries.
void windows_tls(Image &im, bool callback) {
  auto block = [&](Section kind, string name, uint32_t size) {
    auto &s = im.seg[kind];
    s.align(16);
    im.symbols.push_back({std::move(name), kind, s.pos(), size, false, true});
    s.pad(size);
  };
  block(ThreadStart, "__cf_tls_start", 16);
  block(ThreadEnd, "__cf_tls_end", 1);
  block(Writable, "_tls_index", 4);
  auto &directory = im.seg[RoData];
  directory.align(16);
  im.symbols.push_back({"_tls_used", RoData, directory.pos(), 40, false, true});
  for (auto name : {"__cf_tls_start", "__cf_tls_end", "_tls_index"}) {
    directory.ref(Absolute, name);
    directory.u64(0);
  }
  if (callback)
    directory.ref(Absolute, "__cf_tls_callbacks");
  directory.u64(0);
  directory.u32(0);          // zero fill
  directory.u32(0x00500000); // 16-byte alignment
  if (callback) {
    im.symbols.push_back(
        {"__cf_tls_callbacks", RoData, directory.pos(), 16, false, true});
    directory.ref(Absolute, "__cf_tls_callback");
    directory.u64(0);
    directory.u64(0);
  }
}
void darwin_tlv(Image &im, const Data &d) {
  auto &vars = im.seg[ThreadVars];
  im.symbols.push_back({d.name, ThreadVars, vars.pos(), 24, d.local, d.weak});
  vars.ref(Absolute, "_tlv_bootstrap");
  vars.u64(0);
  vars.u64(0); // key supplied by dyld
  vars.ref(Absolute, d.name + "$tlv$init");
  vars.u64(0);
}
} // namespace
Image generate(const Module &m, bool listing) {
  m.verify();
  Image im{m.target};
  im.listing = listing;
  im.dll_imports = m.dll_imports;
  for (auto &d : m.data) {
    if (m.dll_exports.contains(d.name))
      im.directives += " /EXPORT:" + d.name + ",DATA";
    auto k = d.thread_storage ? ThreadData : d.readonly ? RoData : Writable;
    auto &s = im.seg[k];
    s.align(d.align);
    s.max_align = std::max(s.max_align, uint32_t(d.align));
    bool descriptor = d.thread_storage && m.target.os == Target::Darwin;
    if (descriptor)
      darwin_tlv(im, d);
    im.symbols.push_back({descriptor ? d.name + "$tlv$init" : d.name, k,
                          s.pos(), uint32_t(d.bytes.size()),
                          descriptor || d.local, !descriptor && d.weak});
    // A COFF import thunk has the function's unprefixed name. The
    // import library supplies the jump through __imp_ with no new frame.
    for (auto &r : d.fixups)
      s.refs.push_back({s.pos() + uint32_t(r.offset),
                        r.rva ? ImageRelative32 : Absolute, r.symbol,
                        r.addend});
    s.data += d.bytes;
  }
  bool thread_init = std::ranges::any_of(m.functions, [](const Function &f) {
    return f.startup == Function::thread_startup;
  });
  if (thread_init)
    im.directives += " /INCLUDE:__dyn_tls_on_demand_init";
  if (m.target.os == Target::Windows && !im.seg[ThreadData].data.empty()) {
    auto has = [&](string_view name) {
      return std::ranges::find(m.functions, name, &Function::name) !=
             m.functions.end();
    };
    if (has("__cf_tls_sdk_callback"))
      windows_sdk_tls(im);
    else if (!thread_init)
      windows_tls(im, has("__cf_tls_callback"));
  }
  for (auto &f : m.functions) {
    if (m.dll_exports.contains(f.name))
      im.directives += " /EXPORT:" + f.name;
    if (f.startup) {
      auto &table =
          im.seg[f.startup == Function::thread_startup ? ThreadInitializers
                 : f.startup == 1                      ? InitArray
                                                       : FiniArray];
      table.ref(Absolute, f.name);
      table.u64(0);
    }
    auto &code = im.seg[Text];
    code.align(16);
    auto start = code.pos();
    switch (m.target.arch) {
    case Target::Wasm64:
      fail("use the WebAssembly module writer");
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
    im.symbols.push_back({f.name, Text, start, code.pos() - start, f.local,
                          f.weak, f.library_fallback});
  }
  im.finish();
  return im;
}
} // namespace cf::backend
