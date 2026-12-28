# Standalone VM target

`vm` is an executable check target. It allows constant evaluation and runtime checks to share a unified set of object storage, pointer, and arithmetic semantics. The goal is to immediately halt the actual execution path of a program when a modeled rule is violated, providing the source code location and call chain. The accuracy of the checks depends on the information preserved by the frontend, the implemented standard rules, and the execution paths that are traversed.

## Operation

Use the project root directory as the working directory and place `build/bin` at the beginning of `PATH`.

~~~sh
cfcpp -std=c++23 --target=vm examples/sum.cpp -o build/sum.cfvm
cfcpp-vm --json build/sum.cfvm
cfcpp --run --json examples/records.cpp
printf '%s\n' 'extern "C" int twice(int x) { return 2*x; }' |
  cfcpp --run --entry=twice --arg=21 --json -
~~~

The last command returns `result=42`. `--entry` uses link symbols, with the example fixing the name using `extern "C"`. `--arg` passes a decimal integer and can be used repeatedly. To test `main(int, char**)`, use `--argv0=name -- arg1 arg2`. Program input can be provided via `--input=TEXT` or `--stdin=FILE`, where the filename `-` indicates reading from standard input. Avoid reading both compilation units and program input from standard input simultaneously.

Without `--json`, the output of the executed program is forwarded, and the process return value is the low eight bits of the program result. With it, a successfully executed tool returns 0, and the standard output is JSON containing `result`, `steps`, `stdout`, and `stderr`. Upon immediate stop, the tool returns a non-zero value, and diagnostics are written to standard error.

When an operation within the target standard library triggers undefined behavior or an error behavior check, the primary diagnostic points to the expression in the user source code that enters that library call. `notes` The location of the failing instruction within the library and any intermediate calls are preserved. If the library invokes a function passed in by the user, the location stops within the user function, preventing errors inside the callback from being attributed to the library entry point.

| Control items | Default value | Meaning |
|---|---|---|
| `--steps` | 1000000 | Explain the execution instruction budget |
| `--depth` | 512 | VM call depth, with a maximum limit of 1024 |
| `--memory` | 67108864 | The storage budget for the interpreted program, in bytes |

These restrictions constrain the partial execution resources of the VM, while compile time, parsing memory, and host overhead should be constrained separately; executing untrusted compiler input still requires the use of an isolated environment.

## Batch execution

`--batch` verifies and loads a named module once. It reads a JSON object
per line from standard input and flushes a response before accepting
the next request. Each execution starts in a fresh VM. Globals, threads,
file state, arguments, input and execution budgets are independent.

~~~sh
printf '%s\n' '{"id":"a","args":[6]}' '{"id":"b","args":[9]}' |
  cfcpp-vm --batch --entry=sum tests/ir/loop.json
printf '%s\n' '{}' '{}' | cfcpp --run --batch examples/sum.cpp
~~~

The first pair returns 21 and 45. The second command compiles the
source once and runs its entry point twice.

| Optional request field | Meaning |
| --- | --- |
| `id` | String or signed 64-bit integer to echo in the response |
| `entry` | Defined link symbol, defaulting to `--entry`, the image entry point or `main` |
| `args` | Raw signed 64-bit integer arguments, as with repeated `--arg` |
| `argv` | Strings after `argv[0]` for `main`. Embedded nulls are rejected. |
| `input` | Text for the guest's standard input |
| `input_hex` | Hexadecimal bytes for the guest's standard input |

Select one input representation. Program arguments require `main` and
cannot be combined with raw arguments. Supply all inputs and arguments
in each request. The invocation can set `--argv0`, `--steps`, `--depth`
and `--memory`. The module or sources must come from files. Output is
compact JSON Lines on standard output. A request can contain up to
1 MiB excluding its line feed. A final line feed is optional.

Each `cfcpp.vm.result/1` response records a one-based `line` and any
valid request `id`. Status `ok` includes the single-run result, step
count, language mode and output streams. In either JSON mode, a guest
stream containing invalid UTF-8 is returned as `stdout_hex` or
`stderr_hex` in place of the corresponding text field.
Status `error` contains a diagnostic in `error`. Malformed requests,
unknown fields, guest failures and exhausted budgets leave the next
request runnable. A completed stream exits with status 0 even when
individual requests failed. Startup, module and stream failures produce
a nonzero exit status and a diagnostic on standard error.

The [storage suite](verification.md#checked-storage-model) uses this
interface to replay independent tests of byte and bit-field operations.

## Function addresses

Guest definitions take precedence over [virtual C functions](../src/ir/vm.cpp).
The VM assigns an address to a runtime function when a relocation or
address expression first needs it. An indirect call checks the pointer
origin, result type, fixed parameter types, argument count and variadic
boundary before dispatch. These checks use CFIR types, so distinct
source pointer types can share the same representation. A call through
`&std::memcpy`, for example, preserves initialization and provenance
and diagnoses overlap just like a direct call.

Constant evaluation can preserve a function address in an initializer.
This does not make the runtime function callable in a constant expression.
An unresolved symbol still produces `E.vm.unresolved`. A signature
mismatch produces `E.vm.ub.call-type` at the call site.

For comparison, the [Mach-O test loader](../tests/emulate.py) processes
the pointer bind opcodes in
[dyld information](https://github.com/apple-oss-distributions/xnu/blob/main/EXTERNAL_HEADERS/mach-o/loader.h).
Each imported function receives one stub address. The
[same address](../tests/conformance/cases/library/runtime-pointer-table.cpp)
can occur in ordinary data, thread templates and the indirect symbol
table. The model loads at the preferred address and supports the
libSystem imports used by the tests.

## Program termination

The VM models [normal and quick termination](https://timsong-cpp.github.io/cppwp/n4950/support.start.term)
with separate callback stacks. A return from `main` destroys automatic
objects first. Calling `std::exit` leaves the active frames in place and
starts cleanup on the calling guest thread. Its thread-local objects
are destroyed before the VM runs the [interleaved static destructors
and callbacks](../tests/conformance/cases/library/termination-return.cpp)
in reverse registration order. Each callback leaves the stack before it
runs so new registrations are visible to the next iteration.

[`std::quick_exit`](../tests/conformance/cases/library/termination-quick.cpp)
runs only its own handlers. [`std::_Exit`](../tests/conformance/cases/library/termination-immediate.cpp)
returns the status to the caller without cleanup. The guest cannot
terminate the host process. The VM checks handler pointers and signatures
at registration.

## Guest threads

The [interpreter](../src/ir/vm_thread.cpp) stores resumable call frames
for each guest thread. All threads share one instruction budget and one
guest address space. The call-depth limit applies separately to each
thread. The interpreter checks up to 128 simultaneous threads, including
joinable threads that have finished. Their entry points must be guest
functions taking and returning a pointer.

The initial thread and its workers use round-robin scheduling with a
quantum of 256 CFIR instructions. Yielding or waiting for a join can
switch threads earlier. Each worker gets a fresh copy of the
[thread storage template](threads.md), its own error number and its
own active exception context. Variadic argument cursors retain the
identity of their originating call even across a
[context switch](../tests/programs/scheduled_threads.cpp).

Before releasing a worker's storage and unblocking its joiner, the
interpreter runs registered thread destructors. Dereferencing a
[returned address into that storage](../tests/conformance/cases/vm/thread-returned-address.cpp)
then reports `E.vm.ub.lifetime`. The interpreter reports `E.vm.deadlock`
when every remaining thread is blocked on a join or an
[address-based wait](synchronization.md#address-based-waits) with no
pending timeout. A guest comparison and suspension form a single
operation. Busy waits can exhaust the step budget.
A requested sleep advances a virtual clock offset without making the
host wait. If other threads can run, they receive time slices until the
sleep expires.

~~~sh
build/bin/cfcpp --run --json tests/programs/scheduled_threads.cpp
build/bin/cfcpp --run --json --steps=3000000 tests/programs/exception_threads.cpp
~~~

Ordinary execution follows one schedule. Request
[thread schedule analysis](protocol.md#thread-schedule-analysis) for
bounded interleaving exploration, replay and vector clock race checks.
See [coverage and limits](ANALYSIS-VM.md#thread-schedules) before
interpreting a path without an observed violation.

## Signal handlers

[`<csignal>`](../lib/c++/include/csignal) and [`<signal.h>`](../lib/runtime/include/signal.h)
declare the six standard signal numbers and use the target C runtime on
native builds. The Windows value of `SIGABRT` is 22. The other targets
use 6. As with [other C++ signal handlers](https://timsong-cpp.github.io/cppwp/n5050/support.signal),
user code must restrict itself to signal-safe operations.

The VM maintains a disposition for each signal in the guest process.
`raise` delivers a caught signal synchronously on the calling guest
thread. The VM checks that the handler has a compatible function
signature. It blocks a repeated delivery of the same signal until the
handler returns and retains one pending instance. The default disposition
ends guest execution with status 128 plus the signal number. An ignored
signal has no effect. A returning `SIGABRT` handler invoked by `abort`
leads to the usual `E.vm.abort` diagnostic.

Guest signals never reach the host operating system. The VM does not
inject asynchronous hardware signals or check every signal-safety rule.
The [PE and Mach-O test model](../tests/runtime_model.py) calls the
generated machine code using the guest's stack. It models the
[Windows reset on delivery](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/signal?view=msvc-170)
for the signals exercised by the tests.

## Nonlocal jumps

[`<csetjmp>`](../lib/c++/include/csetjmp) and
[`<setjmp.h>`](../lib/runtime/include/setjmp.h) share an opaque array
type. The [C++ restrictions](https://timsong-cpp.github.io/cppwp/n4950/csetjmp.syn)
include jumps that would bypass a nontrivial automatic destructor and
calls in coroutine suspension contexts. The VM does not currently
diagnose every such misuse.

The macro saves the continuation in the calling function. The frontend
emits two CFIR instructions.

| Operation | Operands | Result | Control flow |
| --- | --- | --- | --- |
| `save_context` | `ptr` | `i32` | Continue with zero initially and the jump value on resumption |
| `restore_context` | `ptr, i32` | `void` | Transfer to the saved continuation, mapping zero to one |

The [VM](../src/ir/vm_jump.cpp) records the frame identity, instruction
position, result register and allocation position. The buffer itself
contains an opaque token. A return invalidates the frame's saved
continuations. A jump releases stack storage abandoned on the way back
to the target frame. The checked VM treats modified nonvolatile automatic
storage there as uninitialized. This check works at the allocation
level, so an aggregate with volatile subobjects may need finer tracking.
Heap and static storage retain their contents.

A stale buffer, an overwritten token, a copy at another address or a
destination on another thread produces `E.vm.ub.longjmp`. The checked VM
also applies its ordinary pointer and lifetime checks. Access to a
continuation is unavailable during constant evaluation.

The three native instruction emitters store the stack pointer, frame
pointer, continuation address and nonvolatile registers directly in
the 256-byte, 16-byte-aligned buffer. This includes XMM6 through XMM15
on Windows x86-64, D8 through D15 on AArch64 and the LP64D floating-point
save set on RV64. The floating-point environment remains as it was at
the jump. A cfcpp jump buffer can cross translation units compiled by
cfcpp. Its representation is private to cfcpp and cannot be exchanged
with a system libc jump buffer.

~~~sh
python3 tests/run.py build/bin IR.test_jump_ir Source.test_jump_storage
make conformance TEST_FLAGS='--strict --filter "/setjmp-"'
~~~

## A Reproducible Trap

[vector-pop.cpp](../tests/conformance/cases/vm/vector-pop.cpp) saves a pointer to an element before `pop_back` and then reads the value through it. The allocation still exists, but the element's lifetime has ended.

~~~sh
cfcpp --run --json tests/conformance/cases/vm/vector-pop.cpp
~~~

Observe `code=E.vm.ub.lifetime` and `location`. The native version of the same program has no portable expected output, so the clause test executes this negative case only in the VM. Another class of results `E.vm.limit` can be reproduced with `cfcpp --run --steps=8 --json examples/sum.cpp`.

## Semantic Model

* The frontend retains information about object boundaries, pointer provenance, scope termination, exception cleanup, and unsorted accesses. The target checks are inserted before optimization. The VM represents static objects, automatic objects, dynamic allocations, and exception objects as independent regions and virtual addresses.
* Checks for null pointers, provenance, storage liveness, location, and alignment are performed during read and write operations. Pointers retain their provenance region and the allowed interval. Certain tail pointers may be formed, but access width checks are still required upon dereferencing. Pointer differences require compatible provenance.
* For complete objects declared as `const`, storage is protected after initialization. The `freeze` of CFIR may include a bit mask of the same length as the object. Statically initialized constant data uses the `mutable_bits` field. Set bits correspond to modifiable `mutable` members. Bit fields sharing the same storage unit are checked based on the bits actually accessed, and object write permissions are restored via the `imm=1` of `freeze` at the start of destruction. Coverage includes automatic and static class objects, nested arrays, and virtual base classes. Protection is not yet complete for independent const members in non-const containers, dynamic allocation, overlapping members of various unions, and explicit destruction of individual subobjects.
* A byte can be initialized, indeterminate, erroneous, or outside the lifetime of an object. An allocator can first obtain raw storage, `construct_at` can begin the lifetime of an element, and `destroy_at` can end that lifetime. The VM checks deallocation separately.
* Integer operation checks detect signed overflow, division by zero, unrepresentable quotients, and illegal shift amounts, while the VM also checks for out-of-range floating-point to integer conversions, illegal `bool` representations, indirect calls, and double frees.
* Constant evaluation employs stricter access and external call constraints. When a static assertion or `constexpr` initialization fails, the frontend returns the evaluation error to the source program for diagnostics. In C++26, certain uninitialized reads in automatic storage are individually classified as `E.vm.erroneous.uninitialized`; see [for the expected differences among dialects](../tests/conformance/cases/vm/auto-indeterminate.cpp).
* `cfcpp.vm/1` is a replayable JSON image containing CFIR. The interpreter validates the input, and the runtime only models a limited C interface. Unimplemented symbols, explicit traps, exceptional termination, and resource limits have distinct error types.

### Uninitialized storage

In C++26, bytes of ordinary automatic storage start out erroneous.
Dynamic storage and automatic variables declared
[`[[indeterminate]]`](https://timsong-cpp.github.io/cppwp/n5050/dcl.attr.indet)
start with indeterminate bytes. In earlier modes both kinds of storage
start with indeterminate bytes. Successful stores establish values in the
affected bytes or bit fields.

For a function parameter, the first declaration determines this property.
It survives [template argument deduction](../tests/conformance/cases/language/indeterminate-template.cpp)
and [a change of parameter names](../tests/conformance/cases/vm/indeterminate-template-forward.cpp).
A [later declaration](../tests/conformance/cases/diagnostics/parameter-attribute-late.cpp)
cannot add it. The VM marks storage before constructing a class
parameter. For an [indirect call](../tests/conformance/cases/vm/indeterminate-ctor-indirect.cpp)
it looks up the function at the selected address. This includes the
[final overrider](../tests/conformance/cases/vm/indeterminate-ctor-virtual.cpp)
for virtual dispatch. The optional CFIR function field
`indeterminate_params` lists zero-based pointer argument indices for
these parameters in strictly increasing order. Indexing includes hidden
result and object pointers. The verifier accepts this field for C++26
VM code.

| Operation in C++26 | VM result |
| --- | --- |
| Read an [uninitialized local](../tests/conformance/cases/vm/auto-indeterminate.cpp) | `E.vm.erroneous.uninitialized` |
| Read an [uninitialized field of an annotated parameter](../tests/conformance/cases/vm/indeterminate-parameter-first.cpp) | `E.vm.ub.uninitialized` |
| Copy [erroneous bytes to the heap](../tests/conformance/cases/vm/indeterminate-copy-local-heap.cpp) and then read the integer | `E.vm.erroneous.uninitialized` |
| Read an integer with [both kinds of bytes](../tests/conformance/cases/vm/indeterminate-copy-mixed.cpp) | `E.vm.ub.uninitialized` |
| Copy an [erroneous byte through a function](../tests/conformance/cases/language/byte-transfer-return.cpp) and overwrite it before use | Success |
| [Promote a copied byte](../tests/conformance/cases/vm/byte-transfer-copy.cpp) to `int` | `E.vm.erroneous.uninitialized` at the promotion |
| Read an [indeterminate field surrounded by erroneous bits](../tests/conformance/cases/vm/byte-transfer-annotated-field.cpp) | `E.vm.ub.uninitialized` |

Representation copies preserve the source byte states, including partial
bit-field initialization. Indeterminate bits take precedence over
erroneous bits when evaluating a value under
[basic.indet](https://timsong-cpp.github.io/cppwp/n5050/basic.indet).
For an unsigned ordinary character or `std::byte`, the frontend marks
checked `u8` loads and bit-field loads with `byte_transfer`. These can
pass the category through initialization, assignment, compatible casts,
conditional expressions, parameter passing and return. A scalar transfer
assigns one category to the destination value. A representation copy
retains separate categories even for neighboring fields in one byte.
Observation by arithmetic, a branch, a conversion to another type or a
host builtin stops execution at the point of use. The VM does not choose
a usable numeric value for an erroneous read.

During [constant evaluation](https://timsong-cpp.github.io/cppwp/n5050/expr.const.core),
an lvalue-to-rvalue conversion of an indeterminate object is forbidden.
This includes [explicitly annotated bytes](../tests/conformance/cases/diagnostics/byte-transfer-constexpr-indeterminate.cpp).
A [representation copy](../tests/conformance/cases/language/byte-transfer-constexpr-bit-cast-indeterminate.cpp)
can still preserve the bits. A C++26
[erroneous byte](../tests/conformance/cases/language/byte-transfer-constexpr-local.cpp)
can be replaced before any numeric use. The final constant object must
have valid constituent values. Padding, inactive subobjects and
arbitrary combinations of nested types in `bit_cast` still have
incomplete coverage.

## Coroutines

[Coroutines](coroutines.md) assign independent identities to local objects within a frame on the inspected target. Repeated execution of the same declaration produces new lifetimes. Suspension retains active objects, while leaving the scope or destroying the frame ends their lifetimes. Accessing an ended object through an old pointer reports `E.vm.ub.lifetime`. Handle operations check for null handles, resuming a coroutine that is already executing, and resuming a coroutine that is finally suspended. Failure of these preconditions reports `E.vm.ub.precondition`.

For example, running `cfcpp --run --json tests/conformance/cases/vm/coroutine-local.cpp` reveals the source of stale references. Automatic objects within a frame utilize separate virtual storage, meaning the VM may differ from the native frame in size and address layout. The current checks do not cover all cases of multithreaded handover, forged handles, or storage reuse by all user-defined allocators.

## Dynamic allocation

[Dynamic allocation](allocation.md)tracks the objects created by each `new` expression. The VM checks the form of allocation and deallocation, the matching types, known sizes, and alignment. You can use `cfcpp --run --json tests/conformance/cases/vm/class-new-type.cpp` to verify `E.vm.ub.deallocation` when element types do not match.

## Memory resources

Allocations from a [polymorphic memory resource](memory-resources.md) establish new pointer identities. The VM checks the lifetime of that allocation and its upstream allocations upon access, and verifies boundaries based on the requested number of bytes. Deallocation must also match the original address, size, and alignment. You can use `tests/conformance/cases/vm/pmr-expired.cpp` to check whether old pointers correctly report `E.vm.ub.lifetime` after in-place reallocation in an external buffer.

## Variable arguments

[The parameter list](varargs.md)is tracked per call frame, with the read cursor retaining paired type and source information. `E.vm.ub.va-list`indicates a list lifetime or pairing error, `E.vm.ub.va-exhausted`corresponds to out-of-bounds parameter access, `E.vm.ub.va-type`corresponds to a type mismatch, and `E.vm.ub.va-start`corresponds to a trailing named parameter that does not meet the requirements in older versions. Tests execute these paths within the VM.

## Files and formatted input/output

[The file model](cstdio.md) stores bytes in a memory directory that is independent for each execution. File names do not point to host paths. Virtual standard streams separately receive input and collect output. Format conversions use the type information of object pointers and variadic arguments to check for partial type errors, field ranges, stream lifetimes, and read/write ordering.

## Bit fields

[Class layout and bit-fields](layout.md) specify the selected allocation and alignment rules. When a byte is partially initialized, the VM maintains an additional bit mask for it. Writing to a field does not cause adjacent fields to become initialized. `memcpy` copies the mask. Reading an uninitialized plain integer field in automatic storage reports undefined behavior in C++20 and C++23, and error behavior in C++26.

Consecutive non-zero-width bit-fields share a single memory location under [intro.memory](https://timsong-cpp.github.io/cppwp/n5050/intro.memory) even if they occupy different allocation units. The frontend can identify a subset of direct access paths that are free of ordering conflicts, distinguishing between zero-width bit-fields, ordinary members, and distinct outer objects. The [schedule analysis](ANALYSIS-VM.md#thread-schedules) uses the same field groups for checked accesses, including the selected arm of a conditional. The static check still has limited coverage for dynamic aliases and conditional execution.

## Time queries

The CLI uses [system services](../src/tools/services.cpp) for realtime,
monotonic time and local time. The [embedding API](engine.md#clocks-and-entropy)
uses fixed UTC defaults. The [time adapter](../src/ir/vm_time.cpp)
decodes clock IDs according to the interpreted target. Realtime uses
`0` and monotonic time uses `6` on Darwin or `1` on the checked VM and Linux.
The adapter converts between individual `tm` fields, skips input fields
ignored by `mktime`, and copies each zone abbreviation to read-only
storage with guest pointer provenance. The [time header](chrono.md)
implements UTC conversion, normalization and formatting in target code.

## Explicit replacement and laundering

The [replacement example](../examples/launder.cpp) creates two complete
const objects in the same dynamic storage. The first pointer still
represents the address. Reading the replacement through that pointer
would access an object whose lifetime has ended.
[`std::launder`](https://timsong-cpp.github.io/cppwp/n4950/ptr.launder)
obtains a pointer to the current object. Run the two cases separately.

~~~sh
build/bin/cfcpp --run --json --trace-lifetime examples/launder.cpp
build/bin/cfcpp --run --json --trace-lifetime tests/conformance/cases/vm/launder-stale-const.cpp
~~~

The first program returns 42. The second reports `E.vm.ub.lifetime`.
The [lifetime log](engine.md#object-lifetime-observation) links a stale
access or a successful laundering operation to the replacement.

* [Complete objects](../src/ir/vm_lifetime.cpp) have a pointer generation
  within a storage region. A named local's `alloc` instruction can identify
  its type. A scalar new-expression, placement new, `construct_at` or
  `start_lifetime_as` can record a complete object in all or part of
  a region.
  An exact replacement of a non-const object by the same type, ignoring
  top-level cv, keeps the generation under
  [basic.life](https://timsong-cpp.github.io/cppwp/n5050/basic.life).
  Replacing a complete const object or changing type increments it.
  A stored pointer keeps its generation through guest memory transfers.
* [Storage reuse](https://timsong-cpp.github.io/cppwp/n5050/intro.object)
  can end the lifetime of a complete object even when only some of its
  bytes are reused. The VM indexes disjoint half-open intervals in a
  storage buffer and gives each independent binding its own generation.
  A replacement can span [several occupants](../tests/conformance/cases/library/launder-overlap-bridge.cpp).
  Even a pointer to [an untouched member](../tests/conformance/cases/vm/launder-overlap-head.cpp)
  can become stale. Exact, same-type replacement after an explicit
  destructor can retain the original binding. A later return to the
  original type [after intervening reuse](../tests/conformance/cases/vm/launder-overlap-again.cpp)
  starts a new one.
* The optional `occupants` table in checked CFIR lists each described
  type and possible subobjects at its starting address. A union field can
  reference a type in the table. The VM checks the active member when
  it resolves a member path. A same-type member at the address of an
  inactive member can therefore be recovered. Earlier CFIR images can
  omit the table and use the existing byte and member checks.
* The optional `members` entries describe offsets, extents and strides.
  A record with an array uses one entry for all its elements. This lets
  the VM identify [a member replaced through the original buffer](../tests/conformance/cases/library/launder-member-row.cpp)
  without ending the enclosing lifetime. A member array of unsigned char
  or `std::byte` can [provide storage](https://timsong-cpp.github.io/cppwp/n5050/intro.object)
  for another complete object. The VM maintains separate generations
  for the provider and each occupant. Those intervals can themselves
  [contain more providers](../tests/conformance/cases/library/launder-nested-provider.cpp).
  Reusing the provider's storage invalidates those inner bindings.
  [CFIR tests](../tests/run.py) check the metadata through optimization
  and reject malformed ranges.
* A `packed` instruction limits the alignment required for ordinary
  loads, stores and bit-field accesses through a [packed member](windows.md#structure-packing).
  Its argument is a pointer and its immediate is 1, 2, 4, 8 or 16 bytes.
  Nested projections keep the smaller limit. A static pointer relocation
  can carry the same limit in `packing`. The original pointer, object
  bounds, lifetime checks and required atomic alignment are unchanged.
* [Base pointer arithmetic](https://timsong-cpp.github.io/cppwp/n5050/expr.add)
  treats a base as one element even when it omits the shared storage
  or final padding of a complete object. A relocation's optional
  `base_stride` records the larger complete size. Its addend can
  designate the base or exactly one stride past it. The `lo` and `hi`
  bounds still govern every memory access. Reading through the end
  pointer fails even if the next object occupies that address.
  [Global initializers](../tests/conformance/cases/language/base-stride-global.cpp)
  preserve the original object's identity across evaluations.
  On Microsoft x64 an empty base can have `lo == hi`. The evaluator
  checks the declared type and containing object before accepting
  a [virtual base at an array boundary](../tests/conformance/cases/language/virtual-base-empty-global.cpp).
  Its pointer can move one stride and back. Even at the base address
  its storage range authorizes no byte access.
* [Array decay](https://timsong-cpp.github.io/cppwp/n4950/conv.array)
  narrows pointer arithmetic to the current row. A `bounds` instruction
  with `extra` equal to 1 preserves metadata on an already exact range.
  Taking the address of an entire row preserves the enclosing array.
  [Rebinding an element pointer](../tests/conformance/cases/vm/launder-row-expansion.cpp)
  must not make another row reachable.
* The [C++26 wording](https://timsong-cpp.github.io/cppwp/n5050/ptr.launder)
  also allows a pointer to an element of a live array before that
  element's lifetime starts. See [allocator storage](../tests/conformance/cases/library/launder-allocator.cpp)
  and the corresponding [read without construction](../tests/conformance/cases/vm/launder-allocator-no-read.cpp).
  Laundering performs no initialization or activation. It leaves all
  byte states unchanged.

These checks cover tracked types, scalar replacements in raw storage,
selected array regions and direct union projections. The model has no
general search for implicitly created objects. The complete-object index
excludes allocator blocks, union member paths and ordinary subobjects. The member table
omits bases, potentially overlapping members, bit-fields and references.
Nested arrays of bytes, array replacement, conflicting layouts with
the same local spelling in different translation units and arbitrary
casts can still exceed its type and reachability information. A successful execution alone
does not establish lifetime correctness.

## Lifetime of union members

The checked frontend records the beginning of an enclosing class object's
lifetime separately from the state of its union members. For example,
resetting an [optional inside a variant](../tests/conformance/cases/library/variant-ended-child.cpp)
ends the lifetime of the contained value. The variant can still destroy
that alternative. The interpreter rejects both a read through a pointer
to the old value and a [second destruction of the enclosing object](../tests/conformance/cases/vm/union-destroy-wrapper-twice.cpp)
without reconstruction.

The VM records the currently active member within each storage block by offset and union type. Even when multiple members share the same address, pointers still carry the member path from the outermost to the innermost level. Taking the address of a member does not read the member. When accessing an object through a pointer, reference, or member pointer, the VM verifies this path level by level and reports `E.vm.ub.union` if an inactive member is accessed.

* [Direct assignment](../tests/conformance/cases/language/active-union-change.cpp) first evaluates the two operands, then starts the lifetime of the qualifying member according to [class.union.general](https://timsong-cpp.github.io/cppwp/n5050/class.union.general#5). The unassigned parts of the new member remain in an uninitialized state. Writing indirectly through a pointer alone does not trigger this rule.
* For standard-layout structs that satisfy the current layout checks, the runtime permits reading the [common initial sequence](../tests/conformance/cases/language/active-union-common.cpp). [Constant expressions](../tests/conformance/cases/diagnostics/active-union-commonc.cpp) still require access to the active member.
* Copying an object also copies the active member information. Static initialization and [template argument substitution](../tests/conformance/cases/vm/active-union-template-origin.cpp) also preserve member paths. [Equivalence checks for structured template arguments](../tests/conformance/cases/templates/active-union-template-padding.cpp) ignore bytes left by invalidated old members.

* [Anonymous unions](../tests/conformance/cases/language/anonymous-union-member-equality.cpp)are directly accessible by member name within the scope that contains them. According to [expr.eq](https://timsong-cpp.github.io/cppwp/n5050/expr.eq#4.5), two non-null data member pointers pointing to the same union member group can point to different members and compare as equal. The VM stores the member index separately in the encoding and verifies the selected member after [cross-base adjustment](../tests/conformance/cases/vm/anonymous-union-pm-base.cpp).

The target's CFIR uses `unions` to describe layout, `union_field` to record member selection, and `union_activate` to indicate the start of a lifetime. The `active` of global data and the `path` of relocation entries can be passed between independent tools. The interpreter limits the size of the member path table to approximately one million entries, reporting `E.vm.limit` if this limit is exceeded.

Common initial sequence checking shares layout computation with `is_standard_layout`, `is_layout_compatible`, and member pointer queries. It checks for base class duplication, member access permissions, reference members, nested member types, and alignment requirements, and limits the readable prefix according to actual member offsets. Bit-fields participate in the common initial sequence determination. `common` provides the total number of bytes, while the optional `common_tail` records the number of low-order bits allowed to be read within the last incomplete byte. `[[no_unique_address]]`, aliasing conversions, and storage reuse rules still need to be completed.

### Starting only the array lifetime

C++26 [`std::start_lifetime`](https://timsong-cpp.github.io/cppwp/n5050/obj.lifetime) accepts complete aggregate types that can have their lifetime implicitly started. Repeated calls on a live object have no effect. Starting the lifetime of a union array member does not initialize the slot or start the lifetime of the elements. This allows for the implementation of embedded fixed-capacity containers.

```cpp
#include <memory>
union U { int old; int slots[4]; };
constexpr U table = [] {
  U u;
  std::start_lifetime(u.slots);
  std::construct_at(&u.slots[1], 40);
  u.slots[2] = 2;
  return u;
}();
static_assert(table.slots[1] + table.slots[2] == 42);
```

As per [basic.memobj](https://timsong-cpp.github.io/cppwp/n5050/basic.memobj#11), [inactive slots](../tests/conformance/cases/library/start-lifetime-sparse.cpp) do not contribute values to constant objects. If the lifetime of a struct within a slot is explicitly started, its [plain fields](../tests/conformance/cases/diagnostics/start-lifetime-missing-element-fields.cpp) must be checked individually. `std::is_implicit_lifetime` Provided since C++23. The array itself satisfies this property, but its elements may not.

The C++26 check distinguishes inactive elements from live, uninitialized
ones. `std::start_lifetime(u.arr)` explicitly leaves subobjects inactive.
For implicit creation by [assignment](https://timsong-cpp.github.io/cppwp/n5050/class.union.general#5)
the ordinary C++26 VM starts only the required elements. An access
rejected under this policy can work under a different interpretation.
Use [implicit object analysis](protocol.md#implicit-object-analysis) to
compare the candidate sets of small scalar arrays. The optional
`scalar_element` field on a CFIR union entry identifies the element type
for this analysis.

| Experiment | C++26 VM Observation |
| --- | --- |
| [Switching the active member](../tests/conformance/cases/vm/active-union-subbad.cpp) and then accessing another slot that has never been activated | `E.vm.ub.lifetime` |
| [Accessing an inactive slot after explicitly starting an array](../tests/conformance/cases/vm/active-union-explicit-array.cpp) | `E.vm.ub.lifetime` |
| [Reading after default-initializing an int](../tests/conformance/cases/vm/active-union-explicit-slot.cpp) in place on automatic storage | `E.vm.erroneous.uninitialized` |
| Write one element of an [initialized array](../tests/conformance/cases/language/active-union-filled.cpp) | The values of the remaining elements are preserved. |

In the VM image, the optional `element_size` for array member layout denotes the innermost stride. The `inactive` of constant data is a byte-encoded hexadecimal string, where `00` indicates no additional restriction, `01` indicates out of lifetime, and `02` refers to fields in live class objects that have not yet been started. When omitted, the existing image semantics are inherited. The [test](../tests/checked.py) verifies cross-process optimization, loading, and error localization, and rejects mismatched strides, mask lengths, and states. This representation currently cannot distinguish all empty subobjects with the same address or overlapping bit fields.

## The Boundary with the Standard Abstract Machine

[Clause intro.abstract](https://timsong-cpp.github.io/cppwp/n5050/intro.abstract) permits a specific implementation to choose its evaluation method, provided that the prescribed observable behavior is satisfied in a program with a definition. Reporting undefined behavior immediately upon encounter is the execution strategy of this target. The standard does not prescribe a unified checker interface for all undefined behavior. The criteria for determining violations of library contracts, erroneous behavior, unspecified results, implementation-defined choices, ill-formed programs, and runtime undefined behavior are each distinct.

The current VM implements only a subset of this model, notably lacking all aliasing and dynamic type rules, overlapping subobjects, complete implicit lifetimes, all sequencing relationships, all possible thread interleavings, complete data race detection and arbitrary external library semantics, which means existing checks may produce false negatives or false positives. A single run can only cover the selected paths and implementation choices. Determining whether an arbitrary program ultimately triggers undefined behavior across all inputs and executions is reducible to the halting problem. This limitation does not preclude continuing to improve the step-by-step interpreter's dynamic checks for specific executions.
