# Standards audit

Start with one specific claim. Record the draft clause, observable
behavior, applicable years and examples in the [review list](../tests/conformance/requirements.toml).
A successful translation or execution is evidence for that example.
The review remains a separate judgment. The [historical review](standards.md)
contains earlier results from Apple Silicon.

## Inspect a fixture across editions

~~~sh
make -j2 all
make conformance-strict TEST_FLAGS='-j1 --targets vm --levels 0 --progress 500'
make inventory INVENTORY_FLAGS='--report build/strict.json --matrix build/fixtures.json'
~~~

For a quick plan without running the clause suite, omit `--report`.
The inventory still runs the header and missing-feature probes. VM
observations without a matching result are `UNMEASURED`. See the
[inventory rules](../tests/conformance/README.md#standards-inventory)
for combining reports. Keep the compiler, cases and library frozen.

* `inventory.json` groups clauses by draft. `requirements_by_clause`
  and `requirement_counts` summarize only the named claims.
  `unreviewed_clauses` can include labels with test cases. Review states
  are `implemented`, `partial`, `unimplemented`, `unverified` and
  `known-failure`. Each applies to the stated requirement within one edition.
* `fixtures.json` indexes every case by ID. Each applicable edition has
  a draft, clauses, expected outcome, positive or negative polarity,
  claim-specific evidence roles and an observed VM status. Look up
  `templates/constraint-fold` for an edition difference. A boundary
  example can also expect a diagnostic. An unlinked fixture has no
  inferred support state.
* A negative translation probe for a missing feature lives outside
  passing regression tests. Acceptance, a different location or a different
  code raises `needs_review`. Move a resolved probe into the ordinary
  suite and reassess the claim. A rule requiring several translation
  units may remain unverified even when every file compiles separately.

### Combine measurements

After running the [comparison](#compare-implementations) and the
[external audit](#run-external-tests-and-consumers), attach them to
the corresponding requirement and edition. Add [source coverage](#measure-compiler-source-coverage)
if available. Each input is optional.

~~~sh
make inventory INVENTORY_FLAGS='--report build/strict.json --upstream build/upstream.json --differential build/differential.json --coverage build/coverage.json --matrix build/fixtures.json --html build/review.html'
~~~

Open `build/review.html` in a browser. The single file contains the
matrix, styling, filters and measurements. Filters match an edition,
support state and evidence within the same column. Search accepts
several words, including a clause label, fixture ID or diagnostic code.
Expand a claim to inspect its examples and link to its row. The page
also works offline with scripting disabled. Only following a draft link
requires network access.

The [evidence reader](../tests/conformance/evidence.py) verifies the
compiler and library digests, review list and relevant input trees.
It checks the selected IDs, edition, profiles and source digests and
rejects duplicate or missing rows. Repeating `--upstream` combines
disjoint runs, including library-only runs. Keep bootstrap stages in
their [separate report](#rebuild-the-compiler).

Each run uses a [private copy](../tests/conformance/runner/snapshot.py)
of its tools and inputs. The copy preserves file contents and permissions
with fresh modification times so temporary-file cleanup sees their
actual age. Before writing results the runner checks the copied trees
and executables against the digests recorded at setup.

* `requirements.<name>.editions.<standard>.upstream` lists each
  pinned test, its own expectation and an observation per profile.
  A header failure keeps the header location. With no report the plan
  has `UNMEASURED` entries.
* `upstream.libraries.<name>.<profile>.<standard>` records a third-party
  consumer, expected outcome, actual phase and host syntax control.
  The reader checks the source, include tree, flags, expected arguments
  and output. Adapted headers are marked. A `future` experiment retains
  its base edition and dated resolution. Library consumers have no
  effect on individual claim counts.
* `coverage` checks the current `src/` tree, the target library,
  selected examples and totals recomputed from per-file counts.
  The instrumented compiler digest is recorded independently. Keep
  the raw report for individual source files.
* `comparison` on a local evidence item or fixture edition contains
  the result for each measured compiler configuration. Check
  `reference_mode` for provisional language support. Missing compilers
  stay in the profile metadata. Checked-only modes only have a cfcpp
  row. The VM status from `--report` remains independently visible.
* A report digest links compact rows back to diagnostics in the full
  input. No result changes the review attached to a requirement.

## Compare implementations

~~~sh
make differential DIFFERENTIAL_FLAGS='-j1'
make differential DIFFERENTIAL_FLAGS='--clang clang++-19 --libcxx --edg-gnu --reference-draft -j1'
~~~

The [comparison runner](../tests/conformance/differential.py) selects
reviewed fixtures by default. `--filter` selects IDs directly. Rows
in `build/differential.json` join the same frozen source across the
checked VM, GCC, Clang and [EDG](edg.md). Optional profiles vary the
headers and compatibility options. Inspect `profiles` for the exact
binary, target, available macro and include information, and edition
mode. Missing compilers and inapplicable checks are explicit. Only
`--reference-draft` permits a provisional C++26 reference to participate.
Its actual `__cplusplus` value remains visible.

Reference checks run one at a time. Each compiler command gets a private
process group and a 512 MiB budget. The runner stops the group on timeout,
on a detected memory overrun and when the driver exits. The
[recursive default stress case](../tests/conformance/cases/templates/dependent-value-recursive-default.cpp)
remains active for cfcpp. External profiles report a skip for it because
expanding the repeated defaults can exhaust memory. The reports record
the limits under `reference_limits`.

For longer runs, `--progress 100` emits JSON progress records per
profile. `--raw-directory build/runs` creates a fresh subdirectory
and keeps each completed `cfcpp.tests/1` report there. If a later
compiler is interrupted, inspect those individual reports. Only a
completed comparison can be attached with `--differential`.

A negative reference must reject at the primary source line. Inspect
`reference_diagnostic.expected_line` and `reference_diagnostic.match`.
An error at the requested file and line gives `expected-line` even
if another error appeared first. A compiler accepting the input gives
`accepted`. Otherwise the first parsed error gives `different-line`
or `different-file`, with a basename and line for inspection.
`no-location` means the runner could not extract an error position.
An unavailable reference or an abnormal compiler exit has its own
status and provides no diagnostic match.

Each measured reference profile and edition reports a `differences`
histogram. The four kinds of negative-test mismatch above count
separately. `build` covers other translation or link failures.
`execution` covers an unexpected result from a program that ran.
Only `FAIL` observations enter this histogram. Skips and tool failures
stay in the status counts. Inventory checks the breakdown against
the individual records and reconstructs it for older reports.
Use the *Evidence* filter in the offline review to inspect a single
kind for the selected edition.

VM-only
traps cannot be reproduced by running a native binary. EDG observations
cover translation. A discrepancy can arise from the frontend, headers,
dialect, target, or the expected result. Reduce and review it against the
selected draft. Use `--strict` to fail on reference differences and
unavailable comparisons. Baseline failures and tool errors always fail.

### Check an assignment discrepancy

In [the const member example](../tests/conformance/cases/language/assign-receiver-const.cpp)
the destination contains a const class object with a const-qualified
assignment operator. [The deletion rule](https://timsong-cpp.github.io/cppwp/n4950/class.copy.assign)
distinguishes const non-class members from class subobjects subject
to overload resolution. GCC 14 rejects the example as a const member
in a synthesized assignment. Clang 19 and cfcpp select the const
overload and return 42. The [negative control](../tests/conformance/cases/diagnostics/assign-receiver-const.cpp)
offers only a non-const overload.

### Review an abandoned parse and scalar conversions

~~~sh
make differential DIFFERENTIAL_FLAGS="--filter '/probe-local-|/init-null-|/init-scalar-' --reference-draft --libcxx --edg-gnu -j1"
~~~

* [Local alignment](../tests/conformance/cases/language/probe-local-align.cpp)
  uses a [constant expression](https://timsong-cpp.github.io/cppwp/n4950/dcl.align)
  starting with a functional cast. GCC 14 stops at the inner opening
  parenthesis. Clang 19, EDG 7 and cfcpp accept it. Keep the direct
  spelling to exercise both the parsing decision and subsequent lookup.
* GCC 14 rejects [logical negation of nullptr](../tests/conformance/cases/language/init-null-bool-not.cpp).
  The operand of [logical negation](https://timsong-cpp.github.io/cppwp/n4950/expr.unary.op)
  undergoes a [contextual conversion](https://timsong-cpp.github.io/cppwp/n4950/conv.general).
  Compare direct-initialization with the
  [implicit argument case](../tests/conformance/cases/diagnostics/init-null-bool-arg.cpp).
* EDG 7 accepts the [pointer](../tests/conformance/cases/diagnostics/init-scalar-narrow-pointer.cpp)
  and [floating](../tests/conformance/cases/diagnostics/init-scalar-narrow-real.cpp)
  cases in both tested modes. GCC 14, Clang 19 and cfcpp reject the
  [list narrowing](https://timsong-cpp.github.io/cppwp/n4950/dcl.init.list)
  after selecting a conversion function. EDG observations here only
  check translation.

* Both EDG modes accept [restoring an array bound](../tests/conformance/cases/diagnostics/static-conversion-array-bound.cpp)
  and [initializing a bool reference](../tests/conformance/cases/diagnostics/static-conversion-null-reference.cpp)
  by `static_cast`. Its GNU mode also accepts a
  [function pointer cast to void pointer](../tests/conformance/cases/diagnostics/static-conversion-function-void.cpp).
  GCC 14, Clang 19 and cfcpp reject these casts. The reference test
  passes its result to a function so the C++26 check on returning a
  reference to a temporary cannot hide acceptance of the cast.

### Array addresses and imported references

~~~sh
make differential DIFFERENTIAL_FLAGS="--filter 'argument-array-end|value-one-past' --reference-draft --libcxx --edg-gnu -j1"
~~~

* GCC 14 rejects the [typed](../tests/conformance/cases/templates/argument-array-end.cpp)
  and [deduced](../tests/conformance/cases/templates/value-one-past.cpp)
  one-past template arguments in all three modes. Clang 19, EDG 7 in
  both profiles and cfcpp accept both. The arrays have static storage.
  Each expression uses the address to reach the last element. See
  [constant template arguments](https://timsong-cpp.github.io/cppwp/n4950/temp.arg.nontype#3).
* In separate C++23 module compilations, GCC 14 and Clang 19 both
  return 42 for the [address program](../tests/conformance/cases/modules/object-addresses.cpp).
  GCC 14 rejects [constant reference bindings](../tests/conformance/cases/modules/object-address-reference.cpp)
  when the declarations come from an import and accepts the same
  bindings locally. Clang 19 accepts both. This difference persists
  without a template argument. A [reachable declaration](https://timsong-cpp.github.io/cppwp/n4950/module.reach)
  can supply a [constant-initialized reference](https://timsong-cpp.github.io/cppwp/n4950/expr.const#4)
  even when the referent's own name is hidden.

### Read a library difference

~~~sh
make differential DIFFERENTIAL_FLAGS="--filter 'library/view-(zip|adjacent|cartesian)-' --reference-draft --libcxx"
~~~

The C++23
[window iterator](https://timsong-cpp.github.io/cppwp/n4950/range.adjacent.iterator)
specifies a tuple for its value type. With libstdc++ 14,
[the width-two assertion](../tests/conformance/cases/library/view-adjacent-pairwise.cpp)
instead sees a pair. The
[conversion test](../tests/conformance/cases/library/view-adjacent-conversion.cpp)
uses a const iterator that supports construction from the mutable
iterator but deletes assignment from it. The library attempts an
assignment. Two other useful differences concern the
[exception specification of zip moves](https://timsong-cpp.github.io/cppwp/n4950/range.zip.iterator)
and the
[const product iterator](../tests/conformance/cases/library/view-cartesian-const.cpp).
The latter fails inside the reference header when initializing a pointer
from the address of a pointer. GCC and Clang may share those headers.
Use the recorded include paths and feature-test macros to distinguish
these outcomes from independent frontend results.

The [chunk predicate](../tests/conformance/cases/library/view-chunk-by-member.cpp)
is a pointer to a member function. In the local libstdc++ 14 headers
the predicate wrapper attempts a direct function call. This fails
under both GCC and Clang. The [cache check](../tests/conformance/cases/library/view-chunk-by-cache.cpp)
requires reuse within the original view and checks the copied view's
first chunk independently. The [draft](https://timsong-cpp.github.io/cppwp/n4950/range.chunk.by.view)
requires amortized constant time for repeated calls to `begin`.

The C++20 [join wording](https://timsong-cpp.github.io/cppwp/n4861/range.join)
limits the permitted prvalue inner ranges and declares an outer iterator
return type for arrow access. Both details changed by
[C++23](https://timsong-cpp.github.io/cppwp/n4950/range.join).
Reference libraries may apply the later behavior in earlier modes.
Compare the [version test](../tests/conformance/cases/library/view-join-version.cpp)
and [arrow result](../tests/conformance/cases/library/view-join-arrow-type.cpp)
to the selected draft.

The [default constructor](../tests/conformance/cases/library/view-while-default.cpp)
and [borrowing](../tests/conformance/cases/library/view-while-borrowed.cpp)
examples encode the [edition changes](ranges.md#predicate-prefixes) in
their exit values. A C++20 build that returns the C++23 value appears in
`execution`. Check the library used by the reference before attributing
the result to its frontend.

A failed negative can also indicate a difference in diagnostic location.
For [inconsistent alignment](../tests/conformance/cases/diagnostics/alignas-after-class.cpp),
a reference may point to the first class definition and mention the later
declaration in a note. This counts as `different-line`.
Some EDG configurations diagnose [a deleted assignment](../tests/conformance/cases/diagnostics/defaulted-late-assignment.cpp)
at the class declaration, while the marker points to the out-of-class
definition where the assignment is explicitly defaulted.
For example, the invalid nullary projection in
[adjacent transform](../tests/conformance/cases/library/view-adjacent-transform-void-nullary.cpp)
can be rejected inside the implementation of the empty view. Check the
diagnostic before drawing a conclusion from the count.

## Measure compiler source coverage

~~~sh
make -j2 coverage COVERAGE_CXX=clang++-19 LLVM_COV=llvm-cov-19 \
  LLVM_PROFDATA=llvm-profdata-19 COVERAGE_FLAGS='-j1 --targets vm'
~~~

Use matching LLVM tools. The instrumented build and merged profiles
are under `build/coverage/`. The [runner](../tests/conformance/source_coverage.py)
groups reviewed examples by suite and runs strict checks at `-O0`.
Choose `--filter REGEX` for a different slice or `--all` for the entire
suite. `--targets vm,host` also exercises native code generation.
`build/coverage.json` records covered and mapped lines and branches,
by file under `src/` and by suite. The union uses merged counters.
Summing individual suites would count shared paths more than once.
LLVM's mapping excludes uninstantiated code. These figures cannot be
used as a percentage of language or library conformance.

## Run external tests and consumers

For a local LLVM checkout on Windows, follow the
[LLVMDemangle test](windows.md#building-llvmdemangle). It records
source digests and input and output hashes per API. Distinguish
comparisons against a separately built MSVC client from comparisons
against expected strings in the libc++abi source tree. For LLVM Support,
record the [project object counts and the four-unit client](windows.md#building-llvm-support)
separately. Compare project and source hashes, include failing translations
in the counts and keep C inputs separate. These optional tests use local
inputs outside the pinned selection below.

~~~sh
make upstream UPSTREAM_FLAGS='--fetch --standards 23 --timeout 100 --memory-mib 1300 --progress 1'
make upstream UPSTREAM_FLAGS='--timeout 100 --memory-mib 1300 --progress 5'
~~~

Only `--fetch` downloads missing files into `build/upstream/`. The
[manifest](../tests/conformance/upstream/manifest.toml) pins source
digests, license inputs, expectations and revisions. Archives contribute
selected files only. No upstream build scripts are run. Inspect
`build/upstream.json` for the profile, phase, first diagnostic or VM
result. A `DIFF` records a missed expectation and fails with `--strict`.
An `ERROR`, including a failed consumer control, always fails.

| Selection | Observation |
|---|---|
| `--suite clang` | Selected Clang SemaCXX translation outcomes, including the expected first error site |
| `--suite gcc` | Selected GCC testsuite translation outcomes |
| `--suite libcxx` | Original libc++ test sources with their support files, then a distinct compatibility include path for the intrinsic declaration |
| `--suite library` | A small consumer per library, with a host syntax control and separate options for each profile |

The pinned selection covers 13 Clang SemaCXX, 26 GCC testsuite and
18 libc++ source files. An upstream expectation records the behavior
that the original test requests. For example, the
[Clang explicit instantiation test](https://github.com/llvm/llvm-project/blob/llvmorg-19.1.7/clang/test/SemaCXX/template-ambiguous-overload.cpp)
expects ambiguity. The [local counterpart](../tests/conformance/cases/templates/instantiate-edition-directive.cpp)
separates [C++20 unqualified lookup](https://timsong-cpp.github.io/cppwp/n4861/basic.lookup.unqual)
from [which declarations are nominable](https://timsong-cpp.github.io/cppwp/n4950/basic.scope.scope)
and the [declarator rule](https://timsong-cpp.github.io/cppwp/n4950/dcl.meaning)
when investigating its result in C++23 and later.

The [libc++ support header](https://github.com/llvm/llvm-project/blob/llvmorg-19.1.7/libcxx/test/support/test_macros.h)
uses `<intrin.h>` for its non-GNU, non-Clang optimization barrier.
The original profile uses the target's [compatibility header](../lib/runtime/include/intrin.h).
Its [read/write barrier](https://learn.microsoft.com/en-us/cpp/intrinsics/readwritebarrier?view=msvc-170)
and the separate read and write interfaces use `std::atomic_signal_fence`.
CFIR conservatively lowers all three to a full fence. This is a target
extension outside the standard header count. It makes no claim to
support the rest of the Microsoft intrinsic set. The
`intrin-declaration` comparison instead prepends an isolated directory
containing only a declaration. Neither profile alters the support header.
The [direct test](../tests/frontend.py) also calls the barriers and
checks that the generated code reaches an atomic fence.

The library consumers cover [formatting](../tests/conformance/upstream/fmt.cpp),
[a Catch2 test declaration](../tests/conformance/upstream/catch2.cpp),
[a transform view](../tests/conformance/upstream/range-v3.cpp) and
[JSON object access](../tests/conformance/upstream/json.cpp). The ordinary
fmt and Catch2 probes stop at translation. The header-only fmt profiles,
JSON and the range-v3 adapter also request VM execution. The range-v3
source uses a macro named `template`. Keep its original result separate
from the mechanically renamed, digest-checked profile. This preserves
the [keyword restriction](https://timsong-cpp.github.io/cppwp/n4950/macro.names).
No consumer represents the library's entire test suite.

To also translate the [amalgamated Catch2 implementation](../tests/conformance/upstream/catch2-implementation.cpp)
and the same test registration, use the larger opt-in profiles.

~~~sh
make upstream UPSTREAM_FLAGS='--suite library --standards 23 --filter catch2 --implementations --timeout 140 --memory-mib 1450'
~~~

`amalgamated` uses the original header and implementation together.
`amalgamated-fence` adds cfcpp to the two preprocessor conditions for
Catch2's existing atomic fence and sets `CATCH_CONFIG_NO_POSIX_SIGNALS`.
The adapter includes `<math.h>`, `<ctype.h>` and `<time.h>` for the
global names and supplies a single-threaded `gmtime_r` adapter using
`std::gmtime` on the C++20 and C++23 VM. The host control uses the
system's `gmtime_r`. The harness checks the adapted header digest, isolates the two
include trees and preserves the implementation bytes. Each profile runs
a host syntax check. The adapted profile also executes the test in the
VM with a fixed random seed of 42. It requires exit code zero, empty
standard error and the exact compact report for one test with one
passing assertion. The report retains the arguments, expected output,
actual output and VM step count. This checks registration, startup,
execution and shutdown in a single translation unit.

To compare [the N5050 union rule](https://timsong-cpp.github.io/cppwp/n5050/class.dtor#7)
with the [CWG 3189 experiment](future.md#dated-issue-resolutions), run

~~~sh
make upstream UPSTREAM_FLAGS='--suite library --standards 26 --filter fmt --experiments --timeout 120 --memory-mib 1400'
~~~

The additional `header-only-cwg3189` row uses the same source, header
digest and macros as `header-only`. Its standard is `future` and its
native control still uses C++26. The harness checks the selected profile
in both the translation response and VM result. Keep the experimental
outcome separate from the C++26 total.

## Rebuild the compiler

On Windows, the [CMake self-build](windows.md#building-cfcpp-with-its-own-cmake-toolchain)
also exercises named module discovery, the C protocol client and
the project test binaries. Report this separately from the translation,
link and reproducibility checks below.

~~~sh
make bootstrap-audit BOOTSTRAP_FLAGS='--progress 5 --timeout 120'
make bootstrap-native BOOTSTRAP_SYSROOT=/ \
  BOOTSTRAP_FLAGS='--timeout 150 --memory-mib 1400 --progress 1 --strict'
make bootstrap-native BOOTSTRAP_SYSROOT="$(xcrun --sdk macosx --show-sdk-path)" \
  BOOTSTRAP_FLAGS='--bootstrap-target aarch64-darwin --timeout 180 --memory-mib 2048 --progress 5 --strict'
~~~

The portable census translates each `src/**/*.cpp` independently in
C++23 for the VM. Each successful row has passed preprocessing, checking,
lowering and CFIR verification. POSIX host services need a native sysroot.
The native audit checks the target, file type and digest of each ELF
or Mach-O object, or AMD64 COFF including bigobj. It defaults to x86-64 Linux. A filtered run, for example
`--filter src/backend/elf.cpp`, skips linking.

On arm64 macOS use the installed macOS SDK. Only the bootstrap build
adds [three narrow Darwin headers](../lib/runtime/darwin/bootstrap)
for executable discovery, temporary directories and waiting for child
processes. The SDK supplies the remaining system declarations and
linker inputs. This exercises the compiler's own host dependencies.
Other SDK headers can still require unsupported types or attributes.

A full native run links the first stage. On x86-64 Linux with
`--bootstrap-sysroot /`, arm64 macOS with the Darwin target, or x64
Windows with either Windows target, the
new compiler runs a local template example in the VM, then builds and
runs the same example natively. Both checks expect 42 with empty output.
Cross builds stop after the link check.
Each stage uses a new directory beside `build/bootstrap-native.json`.
The source snapshot, objects, tools and target library remain there
for reducing a failure.

Request `--bootstrap-stages 2` or `3` for a complete rebuild by each
preceding compiler. Use a longer per-process timeout for these slow,
unoptimized stages. The runner uses one job, the same frozen source
and library, `SOURCE_DATE_EPOCH=0`, and the same target macros. It
compares object and executable digests between adjacent stages.
`--strict` also requires identical outputs. A fixed point is useful
evidence of reproducibility for this host and input, with independent
semantic tests still needed.

The audit allows 128 MiB for a compiler translation unit's textual
CFIR and normally 64 MiB for individual probe files. The native link
has a 512 MiB file limit. On macOS `sampled-group-memory` means that
the parent [samples the process group](../tests/conformance/runner/darwin_memory.py)
roughly every 20 ms. It sums the greater of resident size and physical
footprint for each member. Brief peaks can escape sampling. Windows
uses [job memory limits](../tests/conformance/runner/windows_job.py)
for the process tree, including compiler children. Linux uses the
per-process address-space limit `rlimit-as`.
