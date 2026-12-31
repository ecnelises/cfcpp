# In-process compilation and checked execution

Build with `make -j4 core`. For C callers and JSON clients see [checked jobs and replay](protocol.md). The C++23 [API](../src/engine/engine.hpp) is experimental. Compile a consumer with the same host toolchain and standard library as the archive.

```sh
c++ -std=c++23 -Isrc tests/embedding.cpp build/lib/libcfcpp.a -o build/consumer
./build/consumer
```

The consumer supplies its own `main`. A check or checked run takes no temporary project directory, linker, child process, change of directory or redirection of standard streams. The CLI links the same archive with the object encoders and host adapters. The normal installation still installs the tools and their target resources.

```cpp
#include "engine/engine.hpp"

int main() {
  cf::MemoryProject project({
      {"src/main.cpp", "#include \"n.h\"\nint main(){return n;}"},
      {"src/n.h", "constexpr int n=42;"}});
  cf::CompileRequest request{project, {"src/main.cpp"}};
  cf::Engine engine;
  auto check = engine.check(request);
  if (!check || check->rejection)
    return 1;
  auto run = engine.run(request);
  if (!run || run->rejection || run->execution->trap)
    return 2;
  return run->execution->value == 42 ? 0 : 3;
}
```

## Explore parameter initializations

Use the optional third argument of `Engine::run` to request
[argument-order analysis](ANALYSIS-VM.md#argument-order-model).
The engine compiles once and uses fresh fixed guest services and VM
state for each path. For argument orders and thread schedules, the
ordinary execution is the first path. For [implicit object creation](protocol.md#implicit-object-analysis),
`report.representative` selects the first normal return, falling back to
path zero. A replay can use the choices of any fully recorded path.

~~~cpp
cf::AnalysisOptions options{cf::AnalysisOptions::Mode::Explore, 8};
auto run = engine.run(request, {}, &options);
if (run && run->analysis) {
  const auto &path = run->analysis->paths.back();
  if (!path.unrecorded) {
    cf::AnalysisOptions replay{cf::AnalysisOptions::Mode::Replay, 1, 64,
                               path.choices};
    auto again = engine.run(request, {}, &replay);
    // Check again->execution after checking the request and translation.
  }
}
~~~

[Embedding tests](../tests/embedding.cpp) cover validation, isolation,
replay and malformed CFIR metadata. The [wire protocol](protocol.md#argument-order-analysis)
provides the same controls without requiring a C++ client.

To explore [thread schedules](ANALYSIS-VM.md#thread-schedules), set
`options.model = cf::AnalysisOptions::Model::Threads` and choose
`options.quantum`. Use the same model and quantum for replay. Each path
owns its schedule locations in `switches`, its optional witness in
`races.race` and its detection limit in `races.limit`. Always inspect
the later paths even if the first execution returned normally.

## Ownership and results

Keep the project and any optional observers alive until the synchronous call returns. The engine copies the settings, creates a module graph for the request and a semantic context per unit, then returns owned data. A new VM starts for each execution. Its guest files are separate from the compiler input tree. Pass bytes including NULs through `RunOptions::input`. Set `steps`, `memory`, `depth` and `output_limit` to change VM limits. The last limit covers combined stdout and stderr bytes.

* An outer `Result` failure reports a request, input or setup problem.
* A source rejection carries an `Error` with code, location and notes. Warnings remain available even after a rejection.
* A completed run has either a guest value or a trap. Inspect `output`, `errors` and `steps` on the execution. A value such as 45 is a successful guest return.
* Use `compile` for the tree, interface image or typed CFIR. `run` requires the checked VM target. The lower-level `execute` also accepts verified native CFIR under the existing interpreter rules.

## Inputs

Memory projects own a case-sensitive map of relative paths to binary strings. Logical aliases such as `inc/./a.h` use one identity. Absolute paths, root escapes, embedded NULs and duplicate normalized names are invalid. Construction throws `cf::Error` for invalid entries. There is no fallback to host files. A new map represents an edit.

To use the target standard library, include the repository's resource files in the map under `lib/` and set `request.resources = "lib"`. Preserve `c++/include/`, `runtime/include/` and `drafts.json`. Set `include` for ordered user search directories and `module_paths` or `module_files` for precompiled interfaces. The [provider test](../tests/providers.cpp) exercises this with `import std`, a partition and a re-export.

The disk adapter caches probes and reads for a driver invocation. It follows host symlinks and uses canonical paths for header identities. It reads only the requested prefix for a bounded embed. Concurrent edits on disk do not have atomic snapshot semantics. Use an immutable memory project to freeze all inputs before checking.

## Source locations and cancellation

`Loc::file` holds a `SourceName`. It shares immutable path storage with
other locations in one input, including locations retained by template
bodies. Each `#line` filename starts a new spelling. An imported token
table owns one spelling per file index. Copy a location to retain it
after the request. Use `loc.file.str()` for a reference to the underlying
string, or assign a new string to replace that location's path. Embedding
clients using the C++ interface must rebuild for this layout change.
The JSON location fields and wire format are unchanged.

Attach a `SourceMap` through `CompileRequest::sites`. After compilation, call `sites.annotate(json)` on a diagnostic or lifetime log from that request. Sites are numbered per compilation. Byte ranges are zero-based and half-open in the original file including BOM and CRLF bytes. Editor positions use zero-based lines and UTF-16 code units, excluding an initial BOM. A presumed location from `#line` remains separate. Ordinary macro substitutions also report spelling locations. Synthetic instructions, imported interfaces and some lexical errors have no site. Annotate before reusing the map.

A `CancelCheck` callback can stop preprocessing, parsing, constexpr evaluation, lowering and VM execution. Attach it through `CompileRequest::cancel` or `RunOptions::cancel`. A true return unwinds the request with `E.cancelled` and the current stage. Polling is cooperative and does not guarantee an upper bound on latency inside every operation.

## Clocks and entropy

The API defaults to C++23, the VM and a UTC preprocessing timestamp of zero. Set `CompileRequest::epoch` to change the date and time macros. The CLI resolves `SOURCE_DATE_EPOCH` or the current time once.

For execution, [GuestServices](../src/base/services.hpp) defaults to fixed realtime, monotonic and CPU clocks starting at zero. Local time is UTC. Virtual sleeps advance the VM offset and guest file timestamps use the realtime clock. Nonempty `getentropy` requests fail when there is no entropy source. A guest that polls a fixed clock without sleeping can exhaust its step limit.

Override just the services you need and assign the provider to `RunOptions::services`. Keep it alive through the synchronous call. [The embedding test](../tests/embedding.cpp) runs the same module with fixed, overridden and fixed services in succession. The CLI supplies [system clocks, local time and entropy](../src/tools/services.cpp). These inputs can vary between runs.

The engine still uses host floating-point facilities and UTC calendar conversion. VM limits do not bound all frontend work. Run untrusted jobs in an isolated environment.

## Template and constraint observation

Attach a `cf::SemanticTrace` to the compile request before a check or
checked run. To inspect a rejected translation, keep the observer alive
through error handling. Each request resets the observer, including a
request rejected during validation.

```cpp
cf::SemanticTrace trace(200);
request.semantics = &trace;
auto checked = engine.check(request);
auto evidence = trace.json(request.dialect);
```

The [wire format](protocol.md#semantic-observations) keeps the same
prefix at smaller budgets. The observer tracks entity reuse and nested
requests in each source unit. The in-process
[test](../tests/embedding.cpp) covers reuse and failed validation.

## Object lifetime observation

The [object replacement example](../examples/launder.cpp) uses
`--trace-lifetime` on the checked VM. The equivalent request uses
`"observe": ["lifetime"]`. Within `cfcpp.lifetime/1`, each `id` identifies
an event in this run. A `cause` refers back to an earlier event.

| Event | What to inspect |
|---|---|
| `object.begin` | The operation and type, plus the previous type and `transparent` for a replacement |
| `object.end` | Explicit destruction (`destroy`) or loss of the whole binding through partial overlap (`storage-reuse`) |
| `pointer.launder` | The input pointer generation, when tracked, and the generation of the result |
| `pointer.stale` | The generation rejected by the access and the current generation |

Each row has a source location and VM step. `storage` is a run-local
ordinal. `offset` and `bytes` are decimal strings. The `generation`
identifies pointers that can continue to designate a tracked complete
object in this storage. Zero indicates an untracked binding. Transparent
replacement starts a new lifetime while preserving this generation.
Compiler-created locals may already have a generation at the first
observed operation. An event with `previous_generation` can identify
that earlier binding even when no event created it.

[Several objects](../tests/conformance/cases/library/launder-slots.cpp)
can share `storage`. Compare offsets and generations to distinguish them.
A partial overlap emits an end event for each displaced live object in
address order. An exact replacement records the previous generation on
the begin event. The `cause` of a stale access identifies the operation
that invalidated that particular generation. If there is no longer a
tracked object at the accessed offset, `generation` is zero.
A [nested object](../tests/conformance/cases/library/launder-nested-byte.cpp)
can have the same storage ID, offset and length as a distinct enclosing
provider. Use the generation to distinguish their histories.

This is a bounded log of [selected transitions](vm.md#explicit-replacement-and-laundering).
The [protocol tests](../tests/protocol.py) compare enabled, disabled,
truncated and replayed logs. For an exploration the log belongs to the
selected execution. Replay another path's choices to inspect its history.

## Exception propagation and unwinding

Run the [nested handler example](../examples/unwind.cpp) with either interface.

```sh
build/bin/cfcpp --run --json --trace-lifetime examples/unwind.cpp
python3 scripts/request.py --trace-lifetime examples/unwind.cpp | build/bin/cfcpp --request
```

In `lifetime.events`, filter on `kind` beginning with `exception.`.
The first throw creates a log-local `exception_id` equal to the event ID.
Later events for that exception link to their predecessor through `cause`.
The handler changes 20 to 21. Unwinding calls the two destructors in order
2, 1, so the final result is 42.

| Event suffix | Operation |
|---|---|
| `throw` | The exception object of the reported `type` finished initialization |
| `defer` | A destructor threw. Its caller saves the exception while destroying remaining elements, members or bases |
| `unwind` | A destructor call begins during cleanup. Inspect `target_type` and the object's `storage` and byte `offset` |
| `dispatch`, `propagate` | Pass control to a local handler search or return the exception to the caller |
| `catch` | The handler is active after parameter initialization. Its `target_type` can differ from the thrown type or be `...` |
| `rethrow`, `rethrow-pointer` | Resume propagation through a bare throw or a retained exception pointer |
| `leave`, `release` | Exit a handler or free the exception allocation after its last reference |
| `terminate` | Transfer the exception to termination or report an uncaught constant-evaluation exception |

Each event records the VM step, thread, CFIR function and stack depth.
The propagation stack belongs to the thread. A destructor can throw and
handle another exception on that stack. The original identity can travel
to a different thread through a retained pointer. The trace observes
executed operations and omits failed handler matches. A destructor call
can itself fail. Its entry alone gives no evidence of completion.
The [tests](../tests/unwinding.py) also cover partially constructed objects,
cross-thread rethrow, replay and bounds on the log.

## Range-for lifetime observation

Run the [same source](../examples/range-lifetime.cpp) under two editions.

```sh
build/bin/cfcpp --run --json --trace-lifetime -std=c++20 examples/range-lifetime.cpp
build/bin/cfcpp --run --json --trace-lifetime -std=c++23 examples/range-lifetime.cpp
```

| Edition | Cleanup chosen for `Guard{}` | VM order | Return |
|---|---|---|---|
| C++20 / N4861 | End of the full-expression | Lifetime ends, then the return reads `destroyed` | 1 |
| C++23 / N4950 | Exit from the range scope | Return reads `destroyed`, then the lifetime ends | 0 |

This illustrates P2718R0. Lowering records the actual cleanup list for destructible range initializer temporaries. In `cfcpp.lifetime/1`, a VM `lifetime.end` references the decision through `cause`. A `return.read` reports a direct signed 32-bit load used for a return. Only VM events have step numbers. The log describes one execution. It omits other forms of return expressions and does not provide a general destructor trace.

In C++, attach a `cf::LifetimeTrace` to `request.lifetime` before calling `run`. Compilation resets the log. The default capacity is 1,000 events. Overflow sets `truncated` and preserves execution. The annotations live only on the in-process checked module. Existing CFIR, VM images and untraced CLI results keep their formats.

## Roadmap checkpoint

The starting revision was `e2b6f114`. On Apple Silicon, Apple Clang 21 with `-std=c++23 -O2 -g0` initially failed on declarations for `environ`, `mkdtemp`, `getentropy` and mismatched integer types in `strxfrm`. The first runnable baseline includes just those build fixes and separation of the spawn helper. Two of 33 driver, preprocessor, module and checked-VM tests then failed because the linker default was `ld64.lld` outside PATH.

| Work | Evidence | Remaining boundary |
|---|---|---|
| Baseline | `make roadmap` captures 27 CLI observations, streams, status, timings and artifact hashes in `build/roadmap.json` | Compare another build with `ROADMAP_FLAGS='--compare saved.json'`. Timing is excluded from equality. |
| M0 build and lifetime | `make embedding` links only the archive, checks valid → invalid → limit → valid, retains earlier results and switches runtime services | The C++ API is experimental. Each job has its own state. |
| M0 inputs | `make provider-parity` compares 26 disk, memory, JSON, C and replay outcomes including diagnostics, embeds and incompatible interfaces. It also compares all three lifetime logs with the CLI | No content-addressed resource pack or disk change tracking |
| M1 observations | `python3 tests/run.py build/bin Driver.test_lifetime_observations` checks three editions with tracing on and off | Limited macro provenance and lifetime events |
| M1 transport | `make protocol` compares C11, JSON and ordinary CLI execution, tests cancellation, and replays results | Inline snapshots, checked VM only, no historical DR selection |
| M2 desktop | [Worker measurements](worker.md#desktop-measurements) compare Node, Chrome, the native C client and the isolated native CLI | Memory64 required, floating environment operations excluded, mobile devices untested |
| WebAssembly output | `make wasm` executes [Memory64 modules](wasm.md) in Node | Experimental freestanding target, separate from the browser provider |
| Native Darwin | `make darwin` runs native startup, TLS, assembly, and Apple Clang mixed-object tests | Full C++ ABI, cross-unit teardown interleaving and other macOS SDK versions remain unverified |

### Apple Silicon validation

The host ran macOS 27.2 with Apple Clang 21, Apple ld 27106.1 and LLD 24 (`c7dd5f6`). The default and separate build directories produced identical compiler binaries. The stage install ran from outside the repository. The original 27 CLI observations matched, including the three artifact hashes. The in-process and provider tests also passed with AddressSanitizer. The regression runner reported 149 tests with zero failures and 13 skips for unavailable QEMU and Unicorn checks. The LLVM bin directory was on PATH for cross-linking.

```sh
make -j4 roadmap
make darwin DARWIN_FLAGS='--ld=/path/to/llvm/bin/lld'
make regression
make -j4 BUILD=build-asan CXXFLAGS='-std=c++23 -O0 -g0 -fno-omit-frame-pointer -fsanitize=address' LDFLAGS=-fsanitize=address embedding provider-parity
```

The focused suite exercises the VM and native Apple Silicon at `-O0` and `-O2` where execution applies. The standard modes passed 3,712 observations for 389 sources before the final assembly metadata and SDK selection adjustments. After those adjustments, the Darwin tests and all 1,336 future-mode observations for 388 sources passed. These counts cover just the following filter.

```sh
cases='range-for-lifetime|auto-indeterminate|constraint-fold|active-union-subbad|thread-local|/varargs|/va-|/inline-|^modules/|/fenv|/startup|/static-destr|/global-destr|/alignas|/vaarg|/filesystem|/global-|/static-initial|/static-local|/atexit|/alignment|/darwin|/argc|/argv|/errno|/embed|/has-include|/ctime|/time-|/chrono|/zone-|/clock|/random-device|/localtime|/entropy|/current-zone'
make conformance TEST_FLAGS="--strict -j5 --timeout 60 --filter='$cases'"
make future TEST_FLAGS="-j5 --timeout 60 --filter='$cases'"
```

The offline verifier exported 15 obligations for `tests/verification/scalars.cpp` at `-O2` for `aarch64-darwin`. All 32 exported files matched their digest names. Solver results require a separate Z3 run.
