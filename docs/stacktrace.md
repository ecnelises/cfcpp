# Stacktraces and breakpoints

[`<stacktrace>`](../lib/c++/include/stacktrace) supports
[C++23 stacktrace capture](https://timsong-cpp.github.io/cppwp/n4950/stacktrace.basic.cons)
on the VM and all six native targets. The caller can limit the depth,
skip recent calls, or provide an allocator. A failed allocation returns
an empty sequence with the requested allocator.

~~~cpp
#include <iostream>
#include <stacktrace>

void report() {
  auto trace = std::stacktrace::current(0, 8);
  std::cout << trace << '\n';
}

int main() {
  report();
}
~~~

The most recent entry comes first. Each entry prints the function name
followed by the presumed file and line of its call. A sequence numbers
its entries from zero and separates them with newlines. A default entry
has a null native handle, empty descriptions and line zero. A nonempty
entry's native handle points to an immutable call-site descriptor.
It remains valid after return from a function or exit of a worker.
Handle values and their relative order depend on the linked image.

## Recording callers

Including the header enables recording in that translation unit.
Compile with `-fstacktrace` to include callers from files that do not
use the header. Apply the flag to each such file, including any that
can resume a [nonlocal jump](vm.md#nonlocal-jumps). Uninstrumented
functions and the implementation of the target library are omitted.

The [frontend](../src/front/trace.cpp) emits a 16-byte automatic record
per calling activation and a pointer to the innermost record in
[thread-local storage](threads.md). It publishes the record before a
direct or indirect call and restores the previous pointer on return,
exception propagation or resumption at `setjmp`. Each coroutine step
uses the calling thread's current chain. Suspending removes that step.
The chain records active calls only. It cannot reconstruct foreign
frames or recover symbols from another process.

Capture traverses the selected portion twice, first to size the
allocation and then to copy handles. The CFIR representation uses
ordinary addresses, relocations, loads and stores. Replay needs no
external symbol tables, unwinder or debugging information.

## Breakpoints

The C++26 [debugging utilities](https://eel.is/c++draft/debugging.utility)
are available in hosted and freestanding programs. The default
`std::is_debugger_present()` returns false. A program may supply one
replacement definition with the same signature. Each conditional
breakpoint calls the query again.

`std::breakpoint()` emits a CFIR `breakpoint` instruction. Execution
can resume at the following instruction. The native encoding is
`int3` on x86-64, `brk #0` on AArch64 and `ebreak` on RV64. Without a
debugger a native program can terminate. The VM stops execution and
reports `E.vm.breakpoint` at the user call.

~~~sh
python3 tests/run.py build/bin IR.test_stacktrace_ir IR.test_breakpoint_ir
make conformance TEST_FLAGS='--strict --filter "/(stacktrace-|debugging-)"'
~~~
