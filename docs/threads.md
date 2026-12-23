# Thread storage duration

A `thread_local` variable has one object per thread. The same declaration
can yield different addresses on two threads. A pointer passed to another
thread still designates the original object until its lifetime ends. See
[basic.stc.thread](https://eel.is/c++draft/basic.stc.thread) and
[dcl.stc](https://eel.is/c++draft/dcl.stc).

~~~cpp
thread_local int requests;

int next() {
  thread_local int base = requests;
  return ++requests - base;
}
~~~

The first call returns one on each thread. The block variable is implicitly
static and its initialization is guarded on each thread. If evaluation of
the initializer throws, the following call
[tries the initialization again](../tests/conformance/cases/language/thread-local-retry.cpp).
A block `extern` instead names an object with linkage. Its declaration
participates in namespace redeclaration checks while remaining visible
only in its block.

## Initialization and termination

* Constant initialization and zero initialization supply the target's
  initial image. The constant evaluator can compare two addresses of
  the same thread object. A pointer into that object cannot become a
  link-time relocation, including inside an aggregate.
* For [dynamic initialization](https://eel.is/c++draft/basic.start.dynamic)
  of non-block variables the implementation uses deferred initialization.
  Access to a thread variable can run the defining unit's group of
  initializers, in declaration order, once on that thread. A per-thread
  guard allows the later initializers to use earlier objects in the group.
  Separate guards keep inline definitions shared across units. An external
  access uses a symbol-specific hook so that the initializer can reside in
  [another unit](../tests/conformance/cases/language/thread-local-link.cpp).
* Completion of initialization links the object's destructor into a
  per-thread list. Draining the list removes each entry before calling
  its destructor. On normal return from `main` this occurs
  [before static destruction](../tests/conformance/cases/language/thread-local-exit.cpp).
  An object whose block was never entered contributes no destructor.
  See [basic.start.term](https://eel.is/c++draft/basic.start.term).

## IR and target representations

In [CFIR](../src/ir/ir.hpp) a data definition with `"thread_local": true`
supplies the bytes and alignment for a template. The instruction
`thread_addr` returns the current thread's copy of a named object plus an
optional byte displacement. Linkage, symbol renaming and optimization all
preserve this distinction. The [verifier](../src/ir/graph.cpp) checks
address space consistency across uses, including references to symbols
defined in other units. An ordinary data fixup can point from the template
to a static object or function.

| Target | Storage and access |
|---|---|
| x86-64 Linux | ELF `.tdata`, `STT_TLS`, local-exec addressing through `FS:0` and `R_X86_64_TPOFF32` |
| AArch64 Linux | `TPIDR_EL0` and [high and low TLSLE relocations](https://github.com/ARM-software/abi-aa/blob/main/aaelf64/aaelf64.rst) |
| RISC-V Linux | `tp` and [TPREL HI20, ADD and LO12_I relocations](https://riscv-non-isa.github.io/riscv-elf-psabi-doc/) |
| AArch64 Darwin | Mach-O [thread data and variable descriptors](https://github.com/apple-oss-distributions/cctools/blob/main/include/mach-o/loader.h), [TLV page relocations](https://github.com/apple-oss-distributions/cctools/blob/main/include/mach-o/arm64/reloc.h) and a dyld resolver |
| x86-64 and AArch64 Windows | [PE TLS directory](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#the-tls-section), `_tls_index`, a section-relative offset and the thread environment block via `GS` or `X18` |
| Checked VM | [Guest threads](vm.md#guest-threads) with independent data regions, saved call frames and lifetime checks |

Hosted Linux executables use glibc's thread-exit mechanism. The
[standalone Linux CRT](../src/backend/startup.cpp) reads the executable's
`PT_TLS` program header, creates a zero-filled mapping, copies initialized
bytes and installs the initial thread pointer before running constructors.
Darwin uses `_tlv_atexit` in hosted code. With `-ffreestanding`, the Darwin
driver can still resolve the loader's TLV bootstrap through a
[restricted text stub](../lib/runtime/darwin/tlv.tbd). Windows uses a
loader callback for thread and process detach.

## Exceptions

The [native exception implementation](../src/front/unwind.cpp) stores
the exception in transit, the active handler and the uncaught exception
count in the current thread. A process-wide atomic slot holds the
termination handler. Each exception record has an atomic reference count.
The record can stay alive after the originating thread has terminated,
and a thread catching a rethrow can still restore its outer handler.
[Four workers](../tests/programs/exception_threads.cpp) repeatedly
rethrow a shared object inside their own handlers and hand their
individual objects back to the joining thread.

A throwing translation unit has a shared pool of up to 16 slots and a
one MiB limit per pool. Each successful reservation claims its own slot
until the payload destructor has returned. Hosted builds can
[retain more records](../tests/conformance/cases/library/exception-ptr-retained.cpp)
by allocating them on the heap. The deallocation function travels with
a heap record, so a release in another unit returns storage to its
original allocator. A freestanding build traps on exhaustion of its
fixed pool. This is a cfcpp-specific exception ABI.

## Verification and limits

~~~sh
make conformance TEST_FLAGS='--strict --filter "/(thread-local-|block-extern-)"'
python3 tests/run.py build/bin Checked.test_thread_storage_image \
  Source.test_thread_storage_duration Source.test_thread_exceptions \
  Backend.test_thread_sections \
  Backend.test_thread_callbacks
~~~

The [native pthread test](../tests/programs/local_threads.cpp) checks
independent initialization, references, repeated calls, thread reuse and
the destruction order of arrays and enclosing objects. The
[object tests](../tests/backend.py) compile separately and link in both
orders. PE and Mach-O tests use [instruction emulation](../tests/emulate.py)
with explicit models of loader setup and thread-exit calls.

The object emitters support executable-local TLS with alignment up to 16.
Dynamic loading, shared-library TLS models, mixed C++ runtime initialization
protocols and every nonlocal termination path remain outside this coverage.
The VM exercises one schedule and does not detect inter-thread data races. QEMU
tests use Linux user mode. The PE and Mach-O checks still need corresponding
tests on the operating systems themselves.
