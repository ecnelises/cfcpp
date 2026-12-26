#include "backend/backend.hpp"
#include <algorithm>

namespace cf::backend {
using namespace ir;
namespace {
// Linux exposes the program headers of the executable to the initial thread.
// Our static non-PIE link uses the declared virtual addresses directly.
// Read PT_TLS so the same CRT works when the only TLS definition came from
// a separately compiled object.
void initial_thread(Builder &b, Target t) {
  auto at = [&](int base, int n) {
    return b.emit(Add, Ptr, {base, b.literal(n, I64)});
  };
  auto integer = [&](int addr, Type type) {
    return b.emit(Cast, I64, {b.emit(Load, type, {addr})});
  };
  int elf = b.emit(Addr, Ptr, {}, 0, 0, "__ehdr_start");
  int offset = b.emit(Load, I64, {at(elf, 32)});
  int count = integer(at(elf, 56), U16);
  int first = b.emit(Add, Ptr, {elf, offset});
  int size = b.emit(Mul, I64, {count, b.literal(56, I64)});
  int end = b.emit(Add, Ptr, {first, size});
  int slot = b.alloc(8, 8);
  b.emit(Store, Void, {slot, first});
  int test = b.label(), step = b.label(), setup = b.label(), done = b.label();
  b.mark(test);
  int ph = b.emit(Load, Ptr, {slot});
  b.branch(b.emit(Eq, Bool, {ph, end}), done, step);
  b.mark(step);
  b.emit(Store, Void, {slot, at(ph, 56)});
  int kind = b.emit(Load, U32, {ph});
  b.branch(b.emit(Eq, Bool, {kind, b.literal(7, U32)}), setup, test);
  b.mark(setup);
  int source = b.emit(Load, Ptr, {at(ph, 16)});
  int stored = b.emit(Load, I64, {at(ph, 32)});
  int extent = b.emit(Load, I64, {at(ph, 40)});
  // All three ABIs use a page-aligned mapping. The AMD64 block ends at
  // the thread pointer. AArch64 reserves a 16-byte TCB before the block.
  // On RISC-V the first byte of the template is at tp.
  int tp = b.literal(0, I64);
  if (t.arch == Target::X64) {
    int alignment = b.emit(Load, I64, {at(ph, 48)});
    int mask = b.emit(Neg, I64, {alignment});
    int last = b.emit(Sub, I64, {extent, b.literal(1, I64)});
    tp = b.emit(BitAnd, I64, {b.emit(Add, I64, {last, alignment}), mask});
  }
  int extra = b.literal(16, I64);
  int bytes = b.emit(Add, I64, {t.arch == Target::X64 ? tp : extent, extra});
  int mapping = b.emit(Call, Ptr, {bytes, tp}, 0, 0, ".Lcf.tls.map");
  int data = t.arch == Target::ARM64 ? at(mapping, 16) : mapping;
  int index = b.alloc(8, 8);
  b.emit(Store, Void, {index, b.literal(0, I64)});
  int copy = b.label(), next = b.label();
  b.mark(copy);
  int i = b.emit(Load, I64, {index});
  b.branch(b.emit(Eq, Bool, {i, stored}), done, next);
  b.mark(next);
  int from = b.emit(Add, Ptr, {source, i}), to = b.emit(Add, Ptr, {data, i});
  b.emit(Store, Void, {to, b.emit(Load, U8, {from})});
  b.emit(Store, Void, {index, b.emit(Add, I64, {i, b.literal(1, I64)})});
  b.jump(copy);
  b.mark(done);
}
// Map zero-filled memory and install the thread pointer. Only these two
// operations require target instructions outside the portable CRT.
void thread_mapping(Image &im) {
  auto &code = im.seg[Text];
  code.align(16);
  auto first = code.pos();
  if (im.target.arch == Target::X64) {
    // Save the offset, mmap(0, size, 3, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0).
    code.data += unhex(
        "5641b8ffffffff4889fe31ffba0300000041ba220000004531c9b8090000000f05");
    // Store the self pointer and arch_prctl(ARCH_SET_FS, base + offset).
    code.data += unhex("4885c0782041584989c14a8d3400488936bf02100000b89e0000000"
                       "f0585c075044c89c8c30f0b");
  } else if (im.target.arch == Target::ARM64) {
    code.u32(0xaa0003e1); // mov x1, x0
    code.u32(0xaa1f03e0); // mov x0, xzr
    code.u32(0xd2800062); // mov x2, #3
    code.u32(0xd2800443); // mov x3, #34
    code.u32(0x92800004); // mov x4, #-1
    code.u32(0xaa1f03e5); // mov x5, xzr
    code.u32(0xd2801bc8); // mov x8, #222
    code.u32(0xd4000001); // svc #0
    code.u32(0xb7f80060); // tbnz x0, #63, failure
    code.u32(0xd51bd040); // msr tpidr_el0, x0
    code.u32(0xd65f03c0);
    code.u32(0xd4200000);
  } else {
    code.u32(0x00050593); // mv a1, a0
    code.u32(0x00000513); // li a0, 0
    code.u32(0x00300613); // li a2, 3
    code.u32(0x02200693); // li a3, 34
    code.u32(0xfff00713); // li a4, -1
    code.u32(0x00000793); // li a5, 0
    code.u32(0x0de00893); // li a7, 222
    code.u32(0x00000073); // ecall
    code.u32(0x00055463); // bgez a0, success
    code.u32(0x00100073); // ebreak
    code.u32(0x00050213); // mv tp, a0
    code.u32(0x00008067); // ret
  }
  for (auto &sym : im.symbols) {
    if (sym.name == ".Lcf.tls.map")
      sym = {sym.name, Text, first, code.pos() - first, true};
    if (sym.name == "__cf_tls_fini")
      sym.weak = true;
  }
}
// ELF supplies linker-defined bounds. In COFF the CRT contributions are
// sorted by suffix, with null sentinels and possible padding between them.
void walk(Builder &b, string first, string last, bool reverse,
          bool coff = false) {
  int start = b.emit(Addr, Ptr, {}, 0, 0, reverse ? last : first);
  int end = b.emit(Addr, Ptr, {}, 0, 0, reverse ? first : last);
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
  if (coff) {
    int call = b.label();
    b.branch(b.emit(Cast, Bool, {hook}), call, test);
    b.mark(call);
  }
  b.emit(Indirect, Void, {hook});
  b.jump(test);
  b.mark(done);
}
// Keep the architecture-specific entry stub tiny. The portable part of the
// freestanding CRT is built with the same CFIR encoders as the user program.
Module dispatch(Target t, bool tls) {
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
  if (tls)
    initial_thread(b, t);
  walk(b, "__init_array_start", "__init_array_end", false);
  int status = b.emit(Call, I32, {argc, argv, env}, 0, 0, "main");
  if (tls) {
    // An unresolved weak hook is zero in an absolute relocation.
    m.data.push_back(
        {".Lcf.tls.exit", string(8, 0), 8, true, true, {{0, "__cf_tls_fini"}}});
    int ptr = b.emit(Addr, Ptr, {}, 0, 0, ".Lcf.tls.exit");
    int fini = b.emit(Load, Ptr, {ptr});
    int call = b.label(), done = b.label();
    b.branch(b.emit(Cast, Bool, {fini}), call, done);
    b.mark(call);
    b.emit(Indirect, Void, {fini, b.literal(0, Ptr)});
    b.mark(done);
  }
  walk(b, "__fini_array_start", "__fini_array_end", true);
  b.emit(Ret, Void, {status});
  return m;
}
} // namespace
// The UCRT DLL initializes itself. Supply the executable's startup and
// registration stubs when linking directly against its import library.
Image windows_startup(Target t, bool hosted, bool arguments) {
  Module m;
  m.target = t;
  auto &f = m.functions.emplace_back();
  f.name = "__cf_start";
  f.result = hosted ? Void : I32;
  Builder b{f};
  vector<int> args;
  if (hosted && arguments) {
    b.emit(Call, I32, {b.literal(1)}, 0, 0, "_configure_narrow_argv");
    b.emit(Call, I32, {}, 0, 0, "_initialize_narrow_environment");
    int argc = b.emit(Call, Ptr, {}, 0, 0, "__p___argc");
    int argv = b.emit(Call, Ptr, {}, 0, 0, "__p___argv");
    args = {b.emit(Load, I32, {argc}), b.emit(Load, Ptr, {argv})};
  }
  walk(b, "__xc_a", "__xc_z", false, true);
  int status = b.emit(Call, I32, std::move(args), 0, 0, "main");
  walk(b, "__xp_a", "__xp_z", true, true);
  if (hosted) {
    b.emit(Call, Void, {status}, 0, 0, "exit");
    b.emit(Trap);
    for (string name : {"atexit", "at_quick_exit"}) {
      auto &stub = m.functions.emplace_back();
      stub.name = name;
      stub.result = I32;
      stub.params = {Ptr};
      Builder wrapper{stub};
      int fn = wrapper.emit(Arg, Ptr, {}, 0);
      int rc = wrapper.emit(Call, I32, {fn}, 0, 0, "_crt_" + name);
      wrapper.emit(Ret, Void, {rc});
    }
  } else
    b.emit(Ret, Void, {status});
  Image im = generate(m);
  auto marker = [&](string_view name, Section section) {
    auto symbol = std::ranges::find(im.symbols, name, &Symbol::name);
    if (symbol == im.symbols.end() || symbol->section != Undefined)
      fail("missing COFF startup boundary");
    symbol->section = section;
    symbol->size = 8;
    im.seg[section].u64(0);
  };
  marker("__xc_a", InitStart);
  marker("__xc_z", InitEnd);
  marker("__xp_a", FiniStart);
  marker("__xp_z", FiniEnd);
  im.finish();
  return im;
}
Image startup(Target t, bool tls) {
  Image im = generate(dispatch(t, tls));
  if (tls)
    thread_mapping(im);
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
