# Threads and thread storage duration

## Starting and joining threads

[`<thread>`](../lib/c++/include/thread) starts a native worker in a hosted
program. The caller materializes the decayed callable and arguments before
starting the worker. Use `std::ref` or `std::cref` to pass a reference.
The [entry point](../lib/c++/include/__cf/thread) waits for publication of the
handle before invoking the stored values as rvalues. This also makes the
handle available to a worker that refers to its own thread object.

~~~cpp
#include <functional>
#include <thread>

int main() {
  int answer = 0;
  std::thread worker([](int& x) { x = 42; }, std::ref(answer));
  worker.join();
  return answer;
}
~~~

A successful [join](https://eel.is/c++draft/thread.thread.member)
synchronizes with thread completion, including the destruction of the
worker's thread-local objects. Detaching releases the handle. Callers
must keep referenced objects alive until the last access by the worker.
An exception escaping the invocation, destroying a joinable thread or
overwriting a joinable thread calls `std::terminate`.

| Target | Creation and handle | Waiting and release |
| --- | --- | --- |
| Linux and Darwin | `pthread_create` and `pthread_t` | `pthread_join` or `pthread_detach` |
| Windows | [UCRT `_beginthreadex`](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/beginthread-beginthreadex) and a kernel handle | `WaitForSingleObject` and `CloseHandle` |
| Checked VM | Simulated pthreads with a guest identifier | The [scheduler](vm.md#guest-threads) parks a joining thread until the worker exits |

Thread identifiers have a decimal text representation in streams and,
from C++23, in format strings. The default identifier prints as `0`.
`hardware_concurrency()` is a hint. The VM reports one hardware thread.
Relative sleeps use `nanosleep` with retry on interruption or Win32
`Sleep` with millisecond rounding. Absolute waits recheck the supplied clock.

## Cooperative stop requests

A [`jthread`](../lib/c++/include/thread) owns a stop source and a worker.
It passes a `stop_token` before the ordinary arguments when the callable
accepts that form. Destruction and replacement of a joinable worker request
stop and then join it. Stopping is cooperative. A callable that ignores
its token can delay the join indefinitely.

~~~cpp
#include <thread>

int main() {
  int result = 0;
  {
    std::jthread worker([&](std::stop_token token) {
      while (!token.stop_requested())
        std::this_thread::yield();
      result = 42;
    });
  }
  return result;
}
~~~

[`<stop_token>`](../lib/c++/include/stop_token) gives a shared stop state
separate counts for references and live sources. If every source goes away
without requesting stop, remaining tokens still compare equal to one
another and report that stopping is impossible. The first successful
request makes the stop bit permanent and invokes registered callbacks
synchronously. A later registration invokes the callback immediately
on the registering thread.

The [callback list](../lib/c++/include/__cf/stop_state) lives in the state.
Each registration supplies its own links. The requesting thread unlinks
one node at a time and drops the list lock before invoking user code. It
can safely [lose the current node](../tests/conformance/cases/library/stop-self-destroy.cpp)
or the last source while running callbacks. Deregistration from another
thread waits for an invocation of that same callback to return. The
implementation yields on contention and makes no fairness guarantee.

In C++26 [`inplace_stop_source`](../lib/c++/include/__cf/stop_inplace)
owns the state directly. Its tokens and callbacks borrow it and must fit
within the source's lifetime. `never_stop_token` has no state and ignores
registration. See the [stop token concepts](https://timsong-cpp.github.io/cppwp/n5050/stoptoken.concepts)
for the customization contract of `stop_callback_for_t`.

For blocking operations and reusable phases, see
[waiting and synchronization](synchronization.md).

## Thread storage duration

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

When several threads first reach the same
[block static](https://timsong-cpp.github.io/cppwp/n5050/stmt.dcl),
one initializes the object. The others wait until it finishes. A successful
initializer registers destruction before publishing the completed object.
If it throws, a waiting caller can
[retry](../tests/conformance/cases/language/static-guard-retry-throw.cpp).
After publication, callers only need an atomic load of the guard.

Native code polls a byte during contention. The checked VM records the
initializing guest thread in a word and parks other guests on that word.
Both completion and exceptional cleanup wake all waiters. Re-entering
the declaration on the initializing thread triggers
[`E.vm.ub.recursive-init`](../tests/conformance/cases/vm/static-guard-worker.cpp).
If the initializer waits for a worker that needs the same object,
the VM can instead report
[`E.vm.deadlock`](../tests/conformance/cases/vm/static-guard-join.cpp).
The [native test](../tests/programs/static_guards.cpp) checks 64 guards
with six callers, including visibility of subobjects after a retry.

* Constant initialization and zero initialization supply the target's
  initial image. The constant evaluator can compare two addresses of
  the same thread object. A pointer into that object cannot become a
  link-time relocation, including inside an aggregate.
* For [dynamic initialization](https://eel.is/c++draft/basic.start.dynamic)
  of non-block variables most targets use deferred initialization.
  The Microsoft x64 SDK profile also registers the initializers for
  thread startup. Access to a thread variable can run the defining unit's group of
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

Hosted Linux executables use glibc's thread-exit mechanism. When linking
with libc startup files directly, the driver also supplies a weak,
null-valued `__dso_handle` pointer for
[glibc's `atexit`](https://codebrowser.dev/glibc/glibc/stdlib/atexit.c.html).
This is the main-program case of the
[termination ABI](https://itanium-cxx-abi.github.io/cxx-abi/abi.html#dso-dtor).
An explicit CRT object can provide its own definition. The
[standalone Linux CRT](../src/backend/startup.cpp) reads the executable's
`PT_TLS` program header, creates a zero-filled mapping, copies initialized
bytes and installs the initial thread pointer before running constructors.
Darwin uses `_tlv_atexit` in hosted code. With `-ffreestanding`, the Darwin
driver can still resolve the loader's TLV bootstrap through a
[restricted text stub](../lib/runtime/darwin/tlv.tbd). Windows uses the
loader's thread-detach notification for workers. The standalone hosted
EXE startup registers a UCRT callback for normal process exit. A DLL
instead drains the caller's live entries when the loader unloads the DLL.

On x64 with the Microsoft profile and an SDK, VCRuntime owns the PE TLS
directory. CFIR marks a unit's guarded `void()` thread initializer with
`"startup": 2`. The COFF emitter adds it to `.CRT$XDU` so both compilers'
initializers run on the initial thread and at thread attach. When a
DLL loads after a thread has started, a cfcpp access to an external TLS
variable with no defining cfcpp hook calls `__dyn_tls_on_demand_init`.
This covers the same case as MSVC's
[/Zc:tlsGuards](https://learn.microsoft.com/en-us/cpp/build/reference/zc-tlsguards).
Block-scope initializers still run on first entry.

Each cfcpp registration adds one callback to VCRuntime's per-thread
destructor list. The callback drains the newest cfcpp entry and
[any objects constructed by its destructor](../tests/conformance/cases/library/termination-thread-nested.cpp).
It stops before the previous entry so MSVC destructors registered between
the two still run in order. A loader callback in `.CRT$XLB` marks process
detach before the CRT's destructor callback. This keeps pending cfcpp
destructors in the EXE from running after `quick_exit` or `_Exit`.

The [Windows entry point](../src/backend/startup.cpp) walks the
[ordered CRT sections](https://learn.microsoft.com/en-us/cpp/c-runtime-library/crt-initialization)
when linking without an SDK. A [multi-object test](../tests/windows.py)
checks both object orders and optimization levels. Hosted destructors
join the same termination stack as user callbacks when their objects
finish construction.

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
python3 tests/run.py build/bin Checked.test_scheduled_threads Source.test_worker_threads
python3 tests/run.py build/bin Source.test_stop_threads
python3 tests/run.py build/bin Checked.test_thread_storage_image \
  Source.test_thread_storage_duration Source.test_thread_exceptions \
  Backend.test_thread_sections \
  Backend.test_thread_callbacks
~~~

The [stop test](../tests/programs/stop_threads.cpp) races four requests
over 256 rounds, checks exactly one winner per round and distinguishes
already-registered callbacks from late invocations. It covers both shared
and in-place states in C++26. The [worker test](../tests/programs/worker_threads.cpp) checks eight
overlapping thread identities, argument transfer and publication by
thread-local destructors in eight successive batches. The
[VM capacity test](../tests/programs/thread_limit.cpp) fills every slot,
checks cleanup after a failed start, joins the workers and starts a
replacement. The [native thread test](../tests/programs/local_threads.cpp) checks
independent initialization, references, repeated calls, thread reuse and
the destruction order of arrays and enclosing objects. The
[object tests](../tests/backend.py) compile separately and link in both
orders. PE and Mach-O tests use [instruction emulation](../tests/emulate.py)
with explicit models of loader setup and thread-exit calls.
The [import model](../tests/thread_model.py) uses separate register sets,
stacks, TLS, error numbers and exit callbacks. It caps each program at 64
thread creations including the initial thread. Worker stacks and handles
consume the same bounded guest arena as other allocations.

The object emitters support executable-local TLS with alignment up to 16.
The [Windows host checks](windows.md#interoperability-checks) cover mixed
x64 destructor registrations and repeated unload of a DLL containing
thread-local objects. Sharing the objects themselves across DLL boundaries,
unloading with active workers and nonlocal termination need broader checks.
The VM exercises one schedule and does not detect inter-thread data races. QEMU
tests use Linux user mode. The x64 Windows host checks run separately
from the PE emulator.
