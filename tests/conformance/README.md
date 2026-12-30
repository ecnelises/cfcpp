# cfcpp conformance tests

These tests invoke the built tools from source code, with the basis for judgment derived from specific rules in the selected draft. Each file verifies a single observable property. Passing a number of samples only demonstrates that the expected results were obtained for those inputs.

| Pattern | Reference text | Language macros |
|---|---|---|
| C++20 | [N4861](https://timsong-cpp.github.io/cppwp/n4861/) | 202002L |
| C++23 | [N4950](https://timsong-cpp.github.io/cppwp/n4950/) | 202302L |
| C++26 | [N5050](https://timsong-cpp.github.io/cppwp/n5050/) | 202603L |

## Run

Use Python 3.11 or later, and run the following command from the repository root directory.

```sh
make -j4 test
make conformance-all TEST_FLAGS='--reference g++'
make conformance-strict
python3 tests/conformance/run.py --list
python3 tests/conformance/run.py --bin build/bin --targets vm \
  --standards 20,23,26 --filter '^vm/' --levels 0,2 --strict
```

- `make regression` Run compiler, tool protocol, object file, and end-to-end regressions.
- `make test` also runs the [embedding and provider checks](../../docs/engine.md), tests the detector itself and runs clause tests for the VM and build machine targets.
- `make conformance-all` selects the eight matrix targets. The experimental freestanding [Wasm tests](../../docs/wasm.md) run separately with `make wasm`. Optional tools include lld, QEMU user, and the Python Unicorn package. Cross-host Windows and Darwin execution uses CPU emulators with a limited runtime model. Darwin runs natively on Apple Silicon.
- `make conformance-strict` accepts only all PASS. Use `TEST_FLAGS='--targets all'` to extend to all targets. Normal mode allows precisely registered XFAIL and explicit SKIP, so that other regressions can be detected while unimplemented features remain.
- `build/conformance.json` and `build/conformance.xml` are the machine report and the JUnit report, respectively. The full-target and strict-mode outputs are written to the `matrix` and `strict` files in the same directory. Each JSON record includes the draft, clause tag, number, original link, test case summary, target, optimization level, and observations. Different configurations reuse the same source code, so counts must distinguish between the number of unique test cases and the number of runs.

On each run, the compiler, tools, target standard library, simulation loader, and test cases are first copied to an independent temporary directory, and the integrity of the files under test and the parsed metadata is verified by checking that their digests match, after which concurrent tasks are started. Rebuilds during execution do not replace the files used in that round. The `snapshot_sha256` in the JSON records the digests of the tools, standard library directory, test case directory, clause index, and known gap table. Directory digests are computed by sorting relative paths and sequentially appending the UTF-8 path, a zero byte, and the raw SHA-256 bytes of the corresponding file. The system linker, simulator, and reference compiler are provided by the execution environment.

Windows uses up to four I/O threads to prepare and check the snapshot.
The runner reads each private source file once during setup to compare the
parsed metadata and compute the full directory digest in stable path order.
It includes unselected files and extra translation units even during a
filtered run. After the jobs finish, it reads the private files again and
rejects any change to the snapshot. File preparation and test execution run
in separate phases, so `-j` still controls the number of compiler jobs.

Under the same source code, standard version, target, and frontend options, the tester first generates and independently validates an unoptimized IR, then feeds the identical bytes to each optimization level. Each level independently runs the optimizer, code generation, linking, and execution using a separate working directory. The `front_ir_sha256` recorded for each item can be used to verify that the inputs for each level are identical. Failed translations are not reused. Specifying `--repeat-front` allows each optimization level to translate independently from the source code. Since the IR contains paths from the snapshot directory, cross-round comparisons should use the digests of the test case, compiler, and libraries.

When the driver has a sibling `cfcpp-imports` directory, the snapshot also
copies and hashes it as `windows_imports`. A Windows link can reuse each
prebuilt import library whose saved definition matches the frozen runtime.
The driver regenerates missing or stale imports in its temporary directory.

### Standards inventory

`make inventory` writes `build/inventory.json` with a per-edition breakdown
of the test plan and a fresh VM header audit. A zero in `clause_counts`
means no fixture names that label directly. Counts include negative tests.
The default VM outcome is `UNMEASURED`. To include actual observations,
run both commands on the same build and checkout.

~~~sh
make conformance-strict TEST_FLAGS='--targets vm --levels 0 --progress 500'
make inventory INVENTORY_FLAGS='--report build/strict.json'
~~~

The `requirements` table joins [reviewed claims](requirements.toml) to
the same VM observations. Each claim names one clause and applies to the
listed years, defaulting to all three. The review describes the narrow
claim and can be `implemented`, `partial`, `unimplemented`, `unverified`
or `known-failure`. An observed pass never upgrades a review.

Give each fixture one role per claim. A positive case must translate,
a negative case expects a diagnostic or checked trap, and a boundary
case exercises an edge condition. A difference case must change its
expected mode, diagnostic, return or output across the listed editions.
The harness validates fixture IDs and clause tags in every edition.
An unmeasured observation remains `UNMEASURED` even for an implemented
claim. The table is a sample. Several entries share a fixture.

The inventory accepts multiple `--report` inputs for disjoint selections.
It checks the compiler, library, fixture tree (including shared headers
and binary resources), models, clause index and gap table against the
current snapshot. It rejects repeated observations and experimental
profiles. It counts only cfcpp VM results at `-O0` plus translation
checks that have no optimization level. Other levels, host results and
reference compilers remain in the original reports. See the
[standards review](../../docs/standards.md) for an example.

The combined header probe has a 180 second limit per edition. For slow
debug or instrumented builds set `--header-timeout 900` in `INVENTORY_FLAGS`.

Add `--matrix build/fixtures.json` to `INVENTORY_FLAGS` for the
per-case index. It records expected and observed results for each
edition, including the expected diagnostic position where applicable.
`edition_difference` marks changes in expected behavior. Cases without
a reviewed requirement remain searchable. The separate translation
probes in `requirements.toml` can flag a missing feature for another
review when acceptance or diagnostics change.

To link [external observations](../../docs/audit.md#combine-measurements),
pass `--differential build/differential.json` and one or more
`--upstream FILE` arguments to the inventory. Separate upstream runs
must cover disjoint selections. The reader validates their inputs and
compiler identities before joining observations. Each compiler mode
keeps its own status, including provisional draft support. A pinned
case can have both original and adapted results. Neither replaces the
local VM observation or changes the review. Library-only reports are
also accepted. Their observations stay in `upstream.libraries`.

Add `--html build/review.html` to generate an offline review page. The
optional `--coverage build/coverage.json` adds line and branch totals
for the same compiler sources, fixtures and target headers. The build
with instrumentation has a separate compiler digest.

See the [standards audit](../../docs/audit.md) for `make coverage`,
`make differential`, `make upstream`, `make bootstrap-audit` and
`make bootstrap-native`. These measurements have independent reports.
Each selects a specific kind of evidence. For example, an LLVM branch
count measures execution in the compiler, while a clause reference
connects a fixture to a draft section.

### Live progress and resources

Use `--progress 100` for long runs. The runner emits one JSON object
per line on standard error. Standard output still carries the text
summary and failure diagnostics.

~~~sh
python3 tests/conformance/run.py --bin build/bin -j2 --strict \
  --progress 100 --json build/test.json 2>build/test-progress.jsonl
~~~

Records use `cfcpp.progress/1`. The first gives the total planned
observations and zero counts. Each update gives cumulative counts, the
completed observation count and its last case ID, configuration and
status. Updates follow plan order every N observations, on FAIL, ERROR
or XPASS and at the last observation. The process exit status also
accounts for report writing and strict mode. The default interval of
zero disables progress records.

At most two optimization sweeps per worker are submitted at once.
The final report retains one row per observation. The runner streams
JSON and JUnit serialization to temporary files before replacing the
requested reports.

### Exhaustive regression tests for search algorithms

The driver test compiles and executes `tests/programs/searchers.cpp` on the local machine using two optimization levels of C++20. It exhaustively combines all binary patterns of lengths 0 through 6 with all binary texts of lengths 0 through 8, resulting in a total of 64,897 pairs. Expected positions are determined by independent displacement and mask calculations. For each input pair, the first and last iterators returned by the three standard searchers are compared, and the two Boyer-Moore searchers are compared again using a hash that is always zero. This bounded exhaustive search supplements clause-by-clause testing but does not prove correctness for arbitrary lengths.

[Range and order statistics](../../docs/algorithms.md)There are two additional independent model tests.

- [Sequence](../programs/range_sequences.cpp)compares 43,720 pairs of ternary sequences, with text length up to 6 and pattern length up to 3. It also checks the partial order and heap property of each prefix.
- [Order statistics](../programs/order_statistics.cpp)Generate arrays of lengths 1 to 128 according to five distributions, compute the expected values for each rank using independent frequency tables, and verify the partitioning condition and element multiplicities, performing a total of 41,280 selections.

### The independent model of the deque

[The deque](../../docs/containers.md)uses a linear array as a reference, comparing 24,576 modifications, along with constant evaluation, allocators, exceptions, and VM counterexamples separated by clause.

### Independent model of integer arithmetic

[Numerical algorithms and integer boundaries](../../docs/numeric.md) list exhaustive tests for 8-bit inputs, 64-bit random and boundary generators, VM counterexamples, and reference discrepancies. After executing `make arithmetic`, check `build/arithmetic.json`; both optimization levels should show zero discrepancies.

### Linux Cross Execution

The optional cfcpp-sysroot tool unpacks a fixed version of Debian glibc, development files, and Linux UAPI headers into a new directory, requiring Python 3 and dpkg-deb. The initial run requires network access, after which the --offline option can be used to read from a verified archive cache. The --list option outputs all targets, download URLs, sizes, and expected SHA-256 hashes. The --verify option recalculates the file tree digest and checks it against the local manifest to detect unexpected modifications. The manifest resides in the same directory as the files and cannot be used to verify unknown file trees submitted by third parties. The repository does not contain third-party binary files.

~~~sh
build/bin/cfcpp-sysroot --target=aarch64-linux --cache .cache/deb -o build/roots/aarch64-linux
build/bin/cfcpp-sysroot --verify --target=aarch64-linux -o build/roots/aarch64-linux
build/bin/cfcpp --target=aarch64-linux --sysroot=build/roots/aarch64-linux \
  tests/conformance/cases/library/format.cpp -o build/format-arm
qemu-aarch64 -L build/roots/aarch64-linux/usr/aarch64-linux-gnu build/format-arm
~~~

Configure the sysroot, which includes the target libc, startup objects, and dynamic loader, separately for each target. Run the ELF files generated by cfcpp directly in QEMU user mode. The build machine provides only the linker, testing tools, and the external execution environment for the programs under test. Freestanding tests can still be executed when no sysroot is specified, while cross-architecture execution cases that depend on libc are marked as SKIP after IR validation.

```sh
python3 tests/conformance/run.py --strict --targets aarch64-linux,riscv64-linux \
  --sysroot aarch64-linux=/opt/sysroots/aarch64-linux \
  --sysroot riscv64-linux=/opt/sysroots/riscv64-linux
```

Supports target prefixes containing `lib/crt1.o` directly and Debian cross-installation root directories containing `usr/<triple>/lib/crt1.o`. Explicitly specified sysroots are used only for the hosted use cases of the corresponding target. Incorrect directories, duplicate specifications, or usage for unselected targets will cause the entire configuration round to fail.

### Validation boundaries for Windows and Darwin

On Apple Silicon, `--targets vm,host` selects the checked VM and native Darwin. The native runner uses system `ld`, dyld and libSystem. Use `make darwin` for additional split-object and mixed-compiler tests.

On x64 Windows, `--targets x86_64-windows-gnu,x86_64-windows-msvc` runs both
[native ABI profiles](../../docs/windows.md). Hosted filesystem tests
can request `filesystem_links = true` to check the host's link privileges
independently of the implementation. Their native Windows observations
include [the denied operations](../../docs/filesystem.md#checks).

In an x64 Visual Studio developer shell, use `--reference cl` to compare
the same frozen cases with MSVC. The example includes diagnostic and
multi-unit checks. Use `--msvc cl` with `differential.py` to add the same
compiler to a multi-compiler comparison. The result records `x86_64-windows-msvc`
for cl even when cfcpp defaults to `x86_64-windows-gnu`. The selected
cfcpp targets and the reference compiler are scheduled independently.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(diagnostics/binding-inline|language/no-unique-result|modules/implementation)$' --json build-win/cl.json
~~~

The [driver](runner/msvc.py) probes the installed
[`/std` modes](https://learn.microsoft.com/en-us/cpp/build/reference/std-specify-language-standard-version)
with `/Zc:__cplusplus`, `/Zc:preprocessor`, `/permissive-` and `/utf-8`.
It tries the published edition switch before `c++23preview` or
`c++latest`. An ignored option does not count as a supported edition.
The report records the selected options, macro values and compiler version.
Provisional C++26 modes require `--reference-draft`. The driver reads
the provider reported by [`/scanDependencies`](https://learn.microsoft.com/en-us/cpp/build/reference/scandependencies)
for each `.cppm` unit. It also scans a primary `.cpp` whose source contains
a `module` token, including diagnostic tests. If preprocessing leaves no
provider, the primary source keeps the ordinary translation options.
It builds interfaces with `/interface` and implementation partitions
with [`/internalPartition`](https://learn.microsoft.com/en-us/cpp/build/reference/internal-partition).
The driver passes their IFC files to later units in fixture order
using [`/reference`](https://learn.microsoft.com/en-us/cpp/build/reference/module-reference).
A scanner or provider failure counts as a reference error.
For a negative case it checks the source and line of an error and records
the diagnostic code. A warning, a note or an internal compiler failure
cannot satisfy that check.

On Windows, CPython starts each reference command suspended and puts it
in a private [job object](https://learn.microsoft.com/en-us/windows/win32/procthread/job-objects)
before resuming it. The 512 MiB commit limit covers the whole compiler
tree. Closing the job terminates remaining children on exit or timeout.
Output file sizes are sampled during execution. The Windows limit applies
to captured stdout and stderr, without a per-file quota on object files.
If the host prohibits a nested job, the probe fails before the compiler runs.

Reference runs use a single worker by default. On Windows, pass `-j 2`
with `--reference cl` to run two independent cases at a time. The limit
applies to each compiler tree separately. The runner preserves plan order
and records the worker count in `reference_limits.jobs`. Other reference
drivers remain serial. cfcpp-only runs still default to four workers.

For cross-host tests, the linker generates PE32+ and Mach-O files using UCRT import declarations and the libSystem text interface, respectively. The test loader parses the PE import table, the Mach-O indirect symbol table, and dynamic library ordinals, then executes the target machine code in Unicorn. The test model implements only a subset of the declared C interfaces, including heap allocation, basic string operations, [file and formatted input/output](../../docs/cstdio.md). Actual calls to unmodeled interfaces result in test errors. The imports section of the report lists the names of imported functions from the file, including those on the execution path that were not called.

Reports are grouped by engine. Native uses the build machine's system, qemu-user employs the Linux user-mode emulator, unicorn executes only target instructions, unicorn-c-abi-model additionally provides simulated C interfaces, and cfcpp-vm serves as an independent check target. Compile-time checks do not involve an execution engine. CPU simulation cannot verify the real system's loader, full CRT initialization and teardown, dynamic library export versions, exception unwinding, or operating system interfaces. Platform-native tests remain a separate verification requirement.

## Determination rules

| Use Case Mode | Passing conditions |
|---|---|
| accept | The frontend generates the correct IR for the target and standard modes, and independent verification succeeds. |
| constexpr | Includes static assertions, and translation and IR validation succeeded |
| diagnose | Returns the expected structured source program diagnostics, with the file, line, diagnostic number, and specified column all matching. |
| run | After the frontend, independent verification, optimization, code generation, linking, and execution stages, the exit status and standard output and error output match. |
| vm-ub | The program can be compiled into a VM image, and when executed at the specified path, it obtains the corresponding UB classification at the marked line. |
| vm-erroneous | In C++26, the marked line receives the corresponding error behavior classification. |
| vm-policy | Check the other execution strategies of this implementation, such as explicit library precondition traps |

Each error case is permitted only one `// cf-fail` marker. If `E.constexpr` appears within the called function, the call line requiring a constant expression may additionally be marked with `// cf-call`. In this scenario, cfcpp must simultaneously provide the primary diagnostic at `cf-fail` and the call stack note at `cf-call`. This can be verified by comparing against the compiler's error report on the call line. Semantic diagnostic numbers are an engineering convention of cfcpp. The standard requires at least one diagnostic for ill-formed programs that are diagnosable, while the specific wording, numbering, and severity are implementation-defined. Do not use ill-formed programs that do not require a diagnostic as mandatory error cases. For unspecified results, assert only the properties common to all permitted outcomes. When implementation-defined behavior is involved, the implementation model must be specified in the test case.

The intensity of VM checks is part of this project's execution policy. Undefined behavior has no portable runtime result under the C++ standard. Such cases are not sent to the native backend for execution or handed to the reference compiler. Erroneous behavior in C++26 is counted separately. Well-defined cases can request differential verification via `--reference g++`, and are explicitly skipped if the language macros of the selected compiler do not reach the draft values. Diagnostic numbers from the reference compiler are not included in the comparison. Discrepancies must be judged against the standard clauses, and automatically rewriting expected results based on the output of any compiler is prohibited.

### Differences in the contrast of dynamic allocation

- [Alignment parameter retry](cases/language/class-new-aligned.cpp)Based on [N4861](https://timsong-cpp.github.io/cppwp/n4861/expr.new), [N4950](https://timsong-cpp.github.io/cppwp/n4950/expr.new) and [N5050](https://timsong-cpp.github.io/cppwp/n5050/expr.new). If no match is found for ordinary allocation, the alignment argument is added and resolution is attempted again. Both GCC 14 and Clang 19 rejected this program in local C++23 comparisons.
- [When matching a deleted placement delete](cases/diagnostics/class-new-placement-deleted.cpp), cfcpp and Clang 19 report an error at the `new` expression, while GCC 14 accepts it. The [expr.new](https://timsong-cpp.github.io/cppwp/n5050/expr.new#29) in N5050 explicitly requires that the selected function be accessible and not deleted.
- [Non-throwing allocation in constant evaluation](cases/language/class-new-constexpr-nothrow.cpp)is based on [expr.const](https://timsong-cpp.github.io/cppwp/n4950/expr.const)and [new.delete.single](https://timsong-cpp.github.io/cppwp/n4950/new.delete.single).`nothrow`The version is replaceable, and the allocation call is omitted during evaluation. GCC 14 diagnoses it as a call to a non-`constexpr`function in C++20 and C++23, while Clang 19 accepts it in C++23.
- [Implementation strategy test](../frontend.py)Verify separately the actual number of calls cfcpp makes to the global replacement function. The standard permits allocation omission or reuse, so the specific count is not considered for clause coverage.

### Reference compiler and library capabilities

[EDG 7.0](../../docs/edg.md)describes how to run the strict frontend `cpfe`, the configuration with native execution capabilities `eccp`, and the compatibility configuration using the system libstdc++. When comparing only translation results, `--reference-only --reference-kind edg`can be added, while preserving the summary of test cases, drafts, diagnostic locations, and executables.

~~~sh
python3 tests/conformance/run.py --standards 20,23 --reference g++ --json build/gcc.json
python3 tests/conformance/run.py --standards 20,23 --reference clang++ \
  --reference-arg=-stdlib=libc++ --json build/clang.json
~~~

If a test case requires the reference library to provide a specific standardized feature, it may specify `reference_requires = { __cpp_lib_allocate_at_least = 202302 }`. Before testing, the reference compiler preprocesses `<version>` to read the expanded values of these macros. Capabilities below the specified version or missing capabilities only cause the corresponding reference observations to be marked as SKIP. cfcpp is always tested under the selected standard, and strict mode still rejects SKIP. The reported `reference_features` and `reference_args` are used to verify the probing conditions. Do not add skip conditions for features that are claimed to be supported but yield different results.

The [iterator dereference value category](cases/library/iter-custom-move-category.cpp) case differs with GCC 14.2 and libstdc++ as well as with Clang 19.1 and libc++. In C++20 and C++23, both give `int&&` for `std::ranges::iter_move(T{})`. With no ADL customization, `*T{}` selects the rvalue-qualified dereference operator, which returns a `int` prvalue directly. Item 1.2.2 in [N4861](https://timsong-cpp.github.io/cppwp/n4861/iterator.cust.move) and [N4950](https://timsong-cpp.github.io/cppwp/n4950/iterator.cust.move) requires preserving that dereference result. The lvalue-qualified operator returns `int&`, so moving through an lvalue iterator yields `int&&`. The tests assert both expression types separately.

GCC 14.2 with its matching libstdc++ issues no diagnostic for [different iterator value types](cases/diagnostics/search-bm-types.cpp) in the Boyer–Moore case or the [Horspool case](cases/diagnostics/search-horspool-types.cpp). N4861, N4950, and N5050 all require equal iterator value types in the call operators in [func.search.bm](https://timsong-cpp.github.io/cppwp/n5050/func.search.bm) and [func.search.bmh](https://timsong-cpp.github.io/cppwp/n5050/func.search.bmh). Both tests continue to require a compile-time diagnostic.

N4861 and N4950 [dcl.init.list](https://timsong-cpp.github.io/cppwp/n4950/dcl.init.list) distinguish direct binding of a single reference-related element from cases that require a temporary. GCC 14.2 rejects [binding a single array to a reference to an array of unknown bound](cases/language/ref-list-known-to-unknown.cpp) in both editions, and accepts [deducing an array bound from an empty list](cases/diagnostics/ref-list-zero.cpp). Clang 19.1 gives the expected result in both cases, but issues no diagnostic for the [explicit constructor](cases/diagnostics/ref-list-explicit.cpp) case in either edition. Its A and B types are unrelated by inheritance. Under item 3.10 of that clause, the result object requires copy-list-initialization, which precludes selection of that explicit constructor. The three tests retain their original expectations.

GCC 14.2 records one rejection in each of the C++20 and C++23 comparisons for the [address of an array element](cases/templates/value-array-offset.cpp) and the [past-the-end address](cases/templates/value-one-past.cpp) as constant template arguments. Clang 19.1 compiles both editions and returns the expected values. N4861 [expr.const]/11.2 allows static object addresses and past-the-end addresses. [temp.arg.nontype]/3 excludes subobjects of the listed temporary objects, string literals, typeid results, and predefined __func__ variables. N4950 retains the same restriction. Both cases use named arrays with static storage duration. The reference differences and original test expectations are recorded.

Individually checked differences include the [lifetime of a condition object](cases/language/condition-lifetime.cpp). On x86-64 Linux, this case returns 2 when compiled as C++20 or C++23 by GCC 14.2. Clang 19.1 and cfcpp return 42. Reading an independent counter in the increment expression `live` reveals whether the condition variable still exists when that expression runs. [N4950 stmt.for](https://timsong-cpp.github.io/cppwp/n4950/stmt.for) places the increment expression at the end of the equivalent while loop body and executes it before a continue transfers control. Together with [stmt.while](https://timsong-cpp.github.io/cppwp/n4950/stmt.while), this requires the condition object to remain alive while the increment runs. Add `--filter condition-lifetime` to the comparison command above to reproduce the recorded reference failure.

[Custom deleter constraint](cases/library/shared-deleter-constraints.cpp) also retains differential failures under libstdc++ 14.2. The `[util.smartptr.shared.const]` in N4861, [N4950](https://timsong-cpp.github.io/cppwp/n4950/util.smartptr.shared.const#9), and N5050 all require `d(p)` to be a valid expression. Non-callable objects do not satisfy the constraint, so both `is_constructible_v` queries should be false. libc++ 19.1 and cfcpp both pass these two assertions.

The [shared array rollback](cases/library/shared-alloc-rollback.cpp) case throws during construction of the third element. [N4950 util.smartptr.shared.create](https://timsong-cpp.github.io/cppwp/n4950/util.smartptr.shared.create#7) specifies that the first two elements are destroyed in order 2, 1. libstdc++ 14.2 destroys them in order 1, 2, while libc++ 19.1 and cfcpp produce 2, 1. All three implementations release the test allocator storage. The clause also permits `const int[2]` for an overload like `U[N]` in the [const array fill](cases/library/shared-array-const.cpp) case. Both reference libraries reject it during internal allocator instantiation. The test retains the reference failures and continues to check cfcpp.

In C++23, [optional conversion to bool](cases/library/optional-bool.cpp) must convert a `optional<int>` holding zero to a `optional<bool>` holding false. An empty source stays empty. [N4950 optional.ctor](https://timsong-cpp.github.io/cppwp/n4950/optional.ctor#23) excludes the forwarding constructor that accepts the entire optional when the destination is bool. libstdc++ 14.2 returns 1, while libc++ 19.1 and cfcpp return 42. The report retains the reference failure.

The [expected-to-bool conversion](cases/library/expected-bool.cpp) case checks both a contained zero and an error state. Paragraphs 18 and 23 of [N4950 expected.object.cons](https://timsong-cpp.github.io/cppwp/n4950/expected.object.cons) specify the constructor candidates when the destination is bool. libstdc++ 14.2 returns 1. libc++ 19.1 and cfcpp return 42. The [heterogeneous unexpected comparison](cases/library/expected-unexpected.cpp) case hits a private member access error across specializations in the libc++ 19.1 operator template. [expected.un.eq](https://timsong-cpp.github.io/cppwp/n4950/expected.un.eq) specifies comparison through the two public error() results. libstdc++ 14.2 and cfcpp both pass. Reproduce the two recorded reference failures with `--filter 'library/expected-(bool|unexpected)$'`.

The [void rvalue observer](cases/library/expected-void-move.cpp) moves a noncopyable error into the exception in the project's [N4950 mode](https://timsong-cpp.github.io/cppwp/n4950/expected.void.obs). The exception must still support [copying from an lvalue](https://timsong-cpp.github.io/cppwp/n4950/except.throw). For this case the C++23 library allocates shared storage for the moved error so [an exception copy can outlive the handler](cases/library/expected-void-exception-lifetime.cpp). [Copyable errors keep independent values](cases/library/expected-exception-copy.cpp). The project applies the explicit copyability mandate from [LWG 3940](https://cplusplus.github.io/LWG/issue3940) in [N5050 mode](https://timsong-cpp.github.io/cppwp/n5050/expected.void.obs). In C++23 mode, libstdc++ 14.2 accepts this program and libc++ 19.1 rejects it.

The [lvalue reference](cases/language/direct-explicit-reference.cpp) and [rvalue reference](cases/language/direct-explicit-rvalue.cpp) direct-initialization cases check whether the `explicit operator int()` that returns a prvalue enters the candidate set. The expected results follow [N4861](https://timsong-cpp.github.io/cppwp/n4861/over.match.ref), [N4950](https://timsong-cpp.github.io/cppwp/n4950/over.match.ref), [N5050](https://timsong-cpp.github.io/cppwp/n5050/over.match.ref), and the corresponding [dcl.init.ref](https://timsong-cpp.github.io/cppwp/n5050/dcl.init.ref) clauses. In C++20 both cases require diagnostics. In C++23 only `int&&` should pass. In C++26 both should pass. GCC 14.2 rejects both cases in C++20 and C++23, while Clang 19.1 accepts both in those editions. Reproduce the recorded reference failures with `--filter direct-explicit-`.

Two reproducible reference differences are noteworthy. In the Clang 19 and libc++ 19 combination tested here, a negative dynamic array length throws `bad_alloc`, whereas [expr.new](https://timsong-cpp.github.io/cppwp/n4950/expr.new) requires it to be catchable by `bad_array_new_length`. When applying `{:#.3g}` to `0.0001`, this combination yields `0.0001`, while the alternative form of g in [format.string.std](https://timsong-cpp.github.io/cppwp/n4950/format.string.std) should preserve trailing zeros corresponding to the precision. These two items are checked by `language/new-invalid-dynamic` and `library/format-general` respectively, and the discrepancies are retained as FAIL in the report.

### Multiple translation units

The main test case can declare `units = ["units/math.cppm", "units/math.cppu"]`. File paths are relative to the main test case, and independent translation units are listed in dependency order with dependencies first. The extension can be `.cppm`, `.cppu`, or `.cc`. Each auxiliary file is individually verified against its SHA-256 hash, which is recorded in `unit_sha256`. The snapshot also includes a whole-tree digest for resources such as header files. Failures marked in the main file must occur on the corresponding line in that file. Errors within any dependent unit itself cannot serve as expected diagnostics.

The cfcpp frontend receives all units in a single invocation, resolves dependencies, and merges CFIR, while subsequent stages still employ independent verification, optimization, code generation, and execution steps. Module caches and object files from the reference toolchain are stored in separate temporary directories for each test case. Programs containing ordinary `.cc` auxiliary units are directly compiled and linked from their respective object files. For module test cases, the GCC counterpart uses `-fmodules-ts`, whereas the Clang counterpart generates PCM and object files in separate steps. The Clang adapter requires interface files to use simple module declarations on a dedicated line to facilitate explicit name mapping.

Under C++20 and C++23, Clang 19.1 passes the [indirect import ADL](cases/modules/adl-reachable.cpp) and [private fragment](cases/modules/private.cpp) conformance tests, whereas GCC 14.2 rejects the former and reports unimplemented private module fragments. According to the rules of [basic.lookup.argdep](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.argdep), the `value` in the example belongs to the same module and innermost non-inline namespace as the associated entities, allowing the exported function to be found by argument-dependent lookup, while ordinary lookup still cannot directly use the non-forwarded [api::delta](cases/modules/indirect.cpp). These differences are preserved in the reference results.

## Overlapping string modifications

`make string-edits STRING_FLAGS='--native --standard 26 --count 1024'` At both the VM and native optimization levels, check in-place and reallocation modifications against immutable byte slices. See [input generation and boundaries](../../docs/strings.md). `build/string-edits.json` Record the number of inputs for each execution path. Use `--filter '/text-'` to select the corresponding normal, diagnostic, and runtime error cases in clause tests.

## Fixed-width independent bitset model

~~~sh
make bitset BITSET_FLAGS='--standard 26 --native --count 48'
make bitset BITSET_FLAGS='--standard 20 --widths 0 63 64 65 129'
~~~

[Generators](../bitset_exact.py)are compared against `std::bitset<N>`using Python arbitrary-precision integers. Each input consists of two non-negative integers and a shift amount. The result is restricted to the low N bits, with word boundaries, the bit width itself, values exceeding the bit width, and the maximum `size_t` selected individually. Each width uses an independent deterministic seed to support isolated replay. On the C++ side, `set`constructs the value bit by bit, then verifies AND, OR, XOR, NOT, left and right shifts, the two original operands, and various counting properties bit by bit from read-only indices. `build/bitset.json`stores the number of inputs, compiler, and source code digest for each bit width.

Clause test `--filter '/bitset-'` See also proxy references, shifts, conversions, exceptions, stream output, hashing, and VM preconditions. Per [bitset.cons], characters exceeding the target width within the valid range must still be checked, see [cases where the discarded portion contains invalid characters](cases/library/bitset-tail.cpp). The libstdc++ used by GCC 14.2 declares `__cpp_lib_constexpr_bitset` as 202202 under C++23, which is lower than the 202207 specified in N4950 [version.syn]. Test cases that directly check the macro retain this discrepancy. Pre-checks for the required capability are performed only for constant evaluation test cases that demand it.

## Exact checks for compile-time ratios

`make ratio` Generate C++ static assertions from arbitrary-precision results computed in Python `fractions.Fraction`, comparing the numerator, denominator, six relations, and result types of the four operations after reducing `std::ratio`. Division by zero and final unrepresentable results each generate ill-formed programs, requiring the frontend to report `E.static_assert` on the line using the alias. The default set includes 49 decimal pairs, 6 large-number boundary cases, and 128 random inputs with fixed seeds.

~~~sh
make ratio RATIO_FLAGS='--standard 26 --target vm --count 512 --seed 314159'
make ratio RATIO_FLAGS='--standard 20 --target x86_64-windows-gnu --count 128 --seed 271828'
~~~

Report `build/ratio.json` retains a summary of the target, version, seed, count, compiler, and generated source code. The target is 64-bit `intmax_t`. The [score implementation](../../lib/c++/include/__cf/ratio_arithmetic) stores the product and difference using two unsigned words. The denominator is first reduced by the greatest common divisor, and then reducible factors are eliminated from the sum or difference. Comparison uses double-word cross-products, including the case where [the two products differ by only 1](cases/library/ratio-neighbor.cpp). The actually declarable SI ratios range from `atto` to `exa`.

## Reproducible floating-point differential tests

`python3 tests/float_diff.py --reference g++ --count 8192 --seed 314159` On the build machine, generate reference outputs and cfcpp O0 and O2 outputs from the same C++23 program. The inputs include finite IEEE 754 binary32 and binary64 bit patterns, covering positive and negative zero, minimum and maximum finite numbers, subnormal numbers, and boundaries of adjacent binary exponents, along with random samples using a fixed seed. Each input checks ten format fields. The script verifies the total number of lines and fields, and prints the mismatched bit patterns, formats, and results from both sides. This differential result is counted separately from clause test cases to avoid treating repeated random sampling as clause coverage.

Another set of independent validators `python3 tests/charconv_exact.py --seed 271828 --count 512` computes expected values using binary search over rationals and binary bit patterns. The inputs include exact midpoints between adjacent floating-point numbers, perturbations on both sides, overflow boundaries, minimum values, long mantissas, and incomplete exponents. It separately checks the error kind, consumed length, output bit pattern, and whether the shortest representation after a successful conversion can round-trip. The validation process does not call host floating-point conversion functions. The reference implementation can be independently verified using `--compiler g++`.

For builds with sanitizers, driver regression tests can extend the timeout for each tool invocation via environment variables, for example `CFCPP_TEST_TIMEOUT=120 python3 tests/run.py build-san/bin`. The default limit is 20 seconds. Clause tests independently accept the `--timeout` parameter. Timeouts are always counted as errors.

## Add or fix test cases

Add a standalone translation unit in `cases/category/case-name.cpp`. The file begins with a block of TOML metadata. Use relative paths as stable test case identifiers. By default, three versions are tested, and `years` can restrict the scope. Use subsections such as `[cxx26]` to override clauses or expected values for different versions. See [const-write.cpp](cases/diagnostics/const-write.cpp) and [auto-indeterminate.cpp](cases/vm/auto-indeterminate.cpp).

```cpp
/* cf-test
purpose = "A non-const lvalue reference cannot bind to a prvalue."
clauses = ["dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
int& bad = 42; // cf-fail
```

When using `run`, explicitly specify a `result` from 0 to 255; the optional `stdin`, `stdout`, and `stderr` are TOML strings that default to empty. The runner passes the UTF-8 bytes of `stdin` to each target and reference implementation, preserving embedded null bytes and newlines, and then compares the two outputs byte by byte. Specify `hosted = true` when host libraries are required. Test compilation or execution exceptions, timeouts, invalid JSON, diagnostic errors, and mismatched outputs all result in failure. The test framework executes the programs in the test cases, so it is advisable to run trusted cases in an isolated test environment.

For standard input containing non-UTF-8 bytes, use `stdin_hex = "2ac2"` to supply bytes 0x2a and 0xc2. `stdin_hex` and `stdin` are mutually exclusive, and the former requires complete hexadecimal byte pairs. The execution report records nonempty input in hexadecimal for reproducibility.

`profile = "constexpr-library-ub"` checks the evaluator policy for a library
precondition violation during constant evaluation. The
[core constant expression rules](https://timsong-cpp.github.io/cppwp/n4950/expr.const)
leave this case unspecified. A reference translates the probe without
requiring the same answer from its evaluator.

`profile = "wide-utf8"` is used to verify the external encoding of the wide-character stream selected for this project. Each cfcpp target performs and verifies byte-by-byte, while the reference implementation only performs translation checks. The number of such test cases is listed in `implementation_profiles`, and the individual items `profile`, `expect`, and `phase` record the implementation conventions, expected, and actual check phases, respectively. Other implementations may use different encodings. The test framework only accepts registered profiles and is limited to `run` mode.

Known implementation gaps are stored in [gaps.toml](gaps.toml). Records must specify the test case, version, phase, diagnostic number, diagnostic feature, and the reason for non-implementation. A failure that does not match a record still fails. If a test case unexpectedly passes, it returns XPASS and causes the test command to fail; after verifying the behavior, delete or narrow the record. Crashes and validator failures cannot be masked by records. Strict mode returns failure for both SKIP and XFAIL.

[Stream test description](../../docs/streams.md) provides reproducible external encoding, file positioning, synchronized output, and hexadecimal floating-point field checks. The internal reserved space of container buffers shall not be a passing condition for character sequence tests.

[clauses.tsv](clauses.tsv) stores only the labels, numbers, and source summaries for each version's directory. You can verify them online using `python3 scripts/clauses.py --check` or read offline snapshots named `n4861-index.html` etc. using `--cache DIR`. The label count includes parent headings and appendices. The number of clauses referenced in tests cannot be converted into a percentage of standard implementation. Routine tests do not access the network.

### Throwing an exception during destruction

The [return object destruction order](cases/language/unwind-order.cpp) case follows the same example in [N4861](https://timsong-cpp.github.io/cppwp/n4861/except.ctor#2), [N4950](https://timsong-cpp.github.io/cppwp/n4950/except.ctor#2), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/except.ctor#2). After constructing the return object, the program destroys local variable 3, and the destructor of another local variable throws. At that point it must destroy return object 2 before destroying the earlier local variable 1. The handler may construct a new return object 4. cfcpp records 3, 2, 1, 4. In C++23 comparisons on x86-64 Linux at `-O0`, GCC 14.2 records 3, 1, 2, 4 and Clang 19.1 records 3, 1, 4.

The same group checks what happens when destruction of a [local variable](cases/language/unwind-returnobj.cpp) or a [temporary](cases/language/unwind-returntemp.cpp) interrupts a return. Clang 19.1 misses destruction of the return object in both cases. When [aggregate members and temporaries are constructed in an interleaved order](cases/language/unwind-aggtemp.cpp), GCC 14.2 destroys only the two temporaries, in order 3, 1. The earlier completed member 2 also requires destruction. Both cfcpp and Clang 19.1 produce 3, 2, 1. The report retains the four GCC 14.2 differences and six Clang 19.1 differences among the 44 C++20 and C++23 comparisons. Repeat the tests with `--filter 'language/unwind-'`.

### Null pointer constants and conditional expressions

[Integer zero and nullptr](cases/language/conditional-null.cpp) are obtained from [expr.cond](https://timsong-cpp.github.io/cppwp/n4950/expr.cond) as `std::nullptr_t`. Suffixed `0u` are also integer literals. According to [conv.ptr](https://timsong-cpp.github.io/cppwp/n4950/conv.ptr), [the zero value produced by an explicit conversion to int](cases/diagnostics/conditional-zero-cast.cpp) does not have the null pointer conversion qualification of the literal. On x86-64 Linux, GCC 14.2 rejects the former case and accepts the latter case under C++20 and C++23. Clang 19.1 and cfcpp accept the former case and diagnose the latter case. Both test cases retain the draft criteria.

### const Default Initialization and Concepts

[N4861 dcl.init](https://timsong-cpp.github.io/cppwp/n4861/dcl.init#7) and [N4950 dcl.init.general](https://timsong-cpp.github.io/cppwp/n4950/dcl.init.general#8) require exactly one variant member with a default member initializer in a nonempty union. The [union with a user-provided destructor](cases/language/const-init-variant.cpp) and the [union with a defaulted destructor](cases/diagnostics/dtor-union-initializer.cpp) both meet that requirement. GCC 14.2 and Clang 19.1 still reject `const U u;` for both unions in C++20 and C++23 modes. The cfcpp oracle expects acceptance as specified by those drafts. N5050 [class.dtor](https://timsong-cpp.github.io/cppwp/n5050/class.dtor#7) adds destructor restrictions. In C++26 the second example should receive a diagnostic for its deleted destructor.

[Concept feature macro](cases/library/concept-version.cpp) directly cross-checks [N4950's version.syn](https://timsong-cpp.github.io/cppwp/n4950/version.syn). The expected lower bound for C++23 is `202207L`. Here, libstdc++ 14 and libc++ 19 both report `202002L` in C++23 mode. This test explicitly checks the macro value, preserving the visible reference discrepancy.

### Same-type arrow proxies

[Re-resolution by ref-qualifier](cases/language/arrow-proxy-ref.cpp) is rewritten layer by layer according to [over.ref](https://timsong-cpp.github.io/cppwp/n4950/over.ref). The first lvalue selects `operator->() &`, and the pure rvalue returned from it selects `operator->() &&`, yielding a plain pointer. GCC 14 returns 42 in C++20, while Clang 19 reports circular pointer delegation. Another [circular use case](cases/diagnostics/arrow-proxy-cycle.cpp) selects the same function each time and returns an lvalue of the same type, requiring a diagnostic.

### Default construction of range views

[Version differences in view constraints](cases/library/subrange-view-policy.cpp) In C++20, the specification follows [N4861's range.view](https://timsong-cpp.github.io/cppwp/n4861/range.view#1). Specifically, `view<T>` requires `default_initializable<T>`. [N4950](https://timsong-cpp.github.io/cppwp/n4950/range.view) and [N5050](https://timsong-cpp.github.io/cppwp/n5050/range.view) do not include this condition. libstdc++ 14 and libc++ 19 also allow examples with deleted default constructors to satisfy `view` in C++20 mode. The reference difference for this version is retained.

### The result of a conversion function is bound to a reference

GCC 14 accepts [initializing an int rvalue reference from a short lvalue](cases/language/rank-result-other.cpp) in C++20 and returns 42. Clang 19 rejects the call. Under [N4861 dcl.init.ref](https://timsong-cpp.github.io/cppwp/n4861/dcl.init.ref), indirect binding first selects a user-defined conversion and then directly initializes the reference from its result. A standard integer promotion is permitted and the reference can bind to the resulting `int` temporary. In the [same-type counterexample](cases/diagnostics/rank-result-reject.cpp), the conversion already returns an `int` lvalue and cannot create an additional same-type temporary by copying.

### Return type of the composite adapter

[The two identity adapters](cases/library/view-all-forward.cpp) composed according to [N4950's range.adaptor.object](https://timsong-cpp.github.io/cppwp/n4950/range.adaptor.object#1) directly invoke the composed object, adhering to the expression equivalence requirements of [func.require](https://timsong-cpp.github.io/cppwp/n4950/func.require#5). Neither the inner nor the outer adapter throws, and both return an array reference. Both GCC 14 and Clang 19 with the default libstdc++ 14 degrade the result to a pointer. GCC 14 also rejects the exception specification assertion. Clang 19 explicitly specified with `-stdlib=libc++` and libc++ 19 passes both checks, and the program returns 42.

[The single_view](cases/library/view-factory-nondefault.cpp) with non-default-constructible elements undergoes the same version evolution. [The single_view](https://timsong-cpp.github.io/cppwp/n4861/range.single.view) in N4861 uses [semiregular-box](https://timsong-cpp.github.io/cppwp/n4861/range.semi.wrap), where default construction may leave a wrapper object without a value. The test only verifies that this construction is feasible, explicitly constructing the element in-place before accessing it. [Starting with N4950](https://timsong-cpp.github.io/cppwp/n4950/range.single.view), default construction requires the element to satisfy `default_initializable`. libstdc++ 14 and libc++ 19 also enforce this requirement under C++20.

### Subobjects of Empty Base Classes and the First Member

The [first array element](cases/library/layout-array-base.cpp) and [nested classes and unions](cases/library/layout-nested-base.cpp) cases verify the recursive definition of M(S) in [N4861 class.prop](https://timsong-cpp.github.io/cppwp/n4861/class.prop), [N4950 class.prop](https://timsong-cpp.github.io/cppwp/n4950/class.prop), and [N5050 class.prop](https://timsong-cpp.github.io/cppwp/n5050/class.prop). Array elements, the first non-static data member of a non-union class, and each union member contribute to this set. A class has a standard layout only if none of its base class types are in the set. GCC 14 classifies some of these types as standard-layout in C++20 and C++23. Clang 19 in C++23 mode agrees with the draft in all three nesting cases. The GCC comparison records failures for both tests.

### Bit-field width and initialization

All three baseline editions require a diagnostic for the [unnamed const bit-field](cases/diagnostics/bit-field-const-padding.cpp) under [class.bit](https://timsong-cpp.github.io/cppwp/n4861/class.bit). GCC 14 accepts the declaration in C++20 and C++23 modes. [Initializing an unsigned char from a six-bit unsigned field](cases/language/bit-field-narrow-width.cpp) qualifies for the bit-width exception in [N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.init.list) and [N5050](https://timsong-cpp.github.io/cppwp/n5050/dcl.init.list), but GCC 14 and Clang 19 still reject it in C++23 mode. The [N4861 narrowing rules](https://timsong-cpp.github.io/cppwp/n4861/dcl.init.list) lack this exception. A separate [diagnostic case](cases/diagnostics/bit-field-narrow-cxx20.cpp) covers it.

### Empty initializer lists and arrays with unknown bounds

[dcl.init.aggr](https://timsong-cpp.github.io/cppwp/n5050/dcl.init.aggr#10) in N5050 explicitly prohibits initializing arrays of unknown bound with an empty brace list. [Both direct binding](cases/diagnostics/list-empty-array-ref.cpp) and[binding through parameters](cases/diagnostics/list-empty-array-call.cpp) require the formation of such temporary arrays. GCC 14 still accepts these two examples when `-std=c++20` and `-std=c++23` are used together with `-pedantic-errors`. Clang 19 rejects them in C++20.

[The overload case](cases/language/list-empty-array-overload.cpp) simultaneously provides candidates with known bounds. cfcpp and Clang 19 select it, while GCC 14 selects the parameter with unknown bounds. [over.ics.list](https://timsong-cpp.github.io/cppwp/n5050/over.ics.list#6) There is no specific rule for the worst conversion when bounds are unknown and there are no elements; current implementations exclude this candidate. The report retains this interpretive difference.

### Exception specifications for referring members and apply

[Lvalue reference members](cases/language/member-init-reference-explicit.cpp) and [rvalue reference members](cases/language/member-init-reference-rvalue.cpp) directly use explicit conversion functions that return references. [class.base.init](https://timsong-cpp.github.io/cppwp/n4950/class.base.init) specifies direct initialization for parenthesized member initialization, and [over.match.ref](https://timsong-cpp.github.io/cppwp/n4950/over.match.ref) allows these candidates. GCC 14 rejects both use cases in C++20 and C++23 modes, while Clang 19 returns 42 in C++23 mode for both.

[The first argument type of the lvalue pair expansion](cases/library/tuple-apply-pair.cpp) is `int&`. [The exception specification for tuple.apply in N4950](https://timsong-cpp.github.io/cppwp/n4950/tuple.apply#2) uses the `get` expression actually forwarded to `invoke`. This call satisfies `noexcept`; Clang 19 with libc++ 19 produces consistent results, while the static assertion fails in GCC 14 with libstdc++ 14.

### Trivial types and deleted special members

[N4950 class.prop](https://timsong-cpp.github.io/cppwp/n4950/class.prop) requires a trivially copyable class to have at least one eligible copy or move operation, and a trivial class must also have an eligible default constructor. [special](https://timsong-cpp.github.io/cppwp/n4950/special) excludes deleted functions from the eligible special members. In C++23 mode, GCC 14 and Clang 19 classify the [class with all copy and move operations deleted](cases/library/trivial-no-transfer.cpp) as trivially copyable. They also classify the [class with an explicitly deleted default constructor](cases/library/trivial-deleted-default.cpp) and the [class whose reference member implicitly deletes its default constructor](cases/library/trivial-reference.cpp) as trivial. The tests assert the draft eligibility rules and keep the differences in the comparison report.

[Empty array conversion](cases/library/tuple-init-empty-array.cpp)Checks tuple-like sources with a length of zero according to [N4950 tuple.cnstr](https://timsong-cpp.github.io/cppwp/n4950/tuple.cnstr#29). The conjunction of an empty parameter pack is true, and the single-element additional constraint does not apply. The empty tuple specialization in libstdc++ 14 lacks this constructor, and the C++23 reference check preserves this difference.

### Allocators and nested pairs

[The allocator.uses.construction](https://timsong-cpp.github.io/cppwp/n4950/allocator.uses.construction) in N4950 provides overloads for constructing elements from a [two-element array](cases/library/allocator-use-pair-like.cpp) and an [object convertible to pair](cases/library/allocator-use-proxy.cpp). Under C++23, both cfcpp and libc++ 19 return 42, while libstdc++ 14 rejects both programs.

For a [tuple containing a pair](cases/library/allocator-use-tuple-pair.cpp), [tuple.cnstr](https://timsong-cpp.github.io/cppwp/n4950/tuple.cnstr#33) applies uses-allocator construction to each element. [N4861](https://timsong-cpp.github.io/cppwp/n4861/allocator.uses.construction#1) and [N4950](https://timsong-cpp.github.io/cppwp/n4950/allocator.uses.construction#1) define that operation in terms of `make_obj_using_allocator`, which handles pair recursively. cfcpp passes the allocator to both members in order and produces `(7 + 20) + (5 + 10) = 42`. libstdc++ 14 returns 12 in C++20 and C++23 modes, as does libc++ 19 in C++23 mode. Recheck this difference as defect reports and reference implementations evolve.

### Unicode identifiers, character literals, and macros

[Character set documentation](../../docs/unicode.md) lists the selected character data and implementation-defined values. The Unicode engine itself uses `make unicode` for validation. Differences in GCC 14 under `-pedantic-errors` include the following groups.

- [Tables 2 and 3 of N4861](https://timsong-cpp.github.io/cppwp/n4861/lex.name) permit certain identifiers that are later excluded by XID or NFC rules, such as [non-ASCII digit starts](cases/language/unicode-dig.cpp), [emoji](cases/language/unicode-emoji.cpp), [decomposed characters](cases/language/unicode-decomp.cpp), and [decomposed Hangul](cases/language/unicode-hanguldecomp.cpp) in C++20. GCC also rejects these inputs in legacy mode.
- [The two mark specifications for the same-level combining marks](cases/language/unicode-composeblocked.cpp) both have a combining class of 230. The first mark cannot combine with A, preventing the subsequent acute accent from crossing it, so the original sequence is already in NFC. GCC diagnoses it as unnormalized, while Clang 19 accepts it. GCC also fails to find [numeric literal operators with escape suffixes](cases/language/unicode-udl.cpp), whereas Clang 19 can parse them.
- [Extra zeros in named escapes](cases/diagnostics/unicode-badhex.cpp)cause the name to differ from the exact name provided by the Unicode database. Both GCC 14 and Clang 19 accept this spelling. cfcpp rejects it according to [N4950's lex.charset](https://timsong-cpp.github.io/cppwp/n4950/lex.charset#5).
- GCC also adopts the newer UTF-8 array initialization rules and `__cpp_char8_t` values in C++20 mode. [feature macro tests](cases/language/unicode-macros.cpp) against the [cpp.predefined](https://timsong-cpp.github.io/cppwp/n4950/cpp.predefined) for each draft, where the value of `__cpp_unicode_characters` is 200704L, while GCC reports 201411L.
- The [in the old draft that cannot be encoded as a single-byte ordinary character](cases/language/unicode-ord.cpp) is conditionally supported. GCC 14 rejects it, while cfcpp accepts it. This item cannot be used to determine which party violates the standard.

### C++23 Explicit Object Parameters

The tests cover the declaration constraints of [dcl.fct](https://timsong-cpp.github.io/cppwp/n4950/dcl.fct), object parameters in [over.match.funcs.general](https://timsong-cpp.github.io/cppwp/n4950/over.match.funcs.general), address-taking rules in [expr.unary.op](https://timsong-cpp.github.io/cppwp/n4950/expr.unary.op), and base class deduction in [temp.deduct.call](https://timsong-cpp.github.io/cppwp/n4950/temp.deduct.call). For [multiple matching base classes](cases/templates/deduce-base-dominated.cpp), a closer match excludes its base classes, and the same applies when another inheritance path directly reaches that base class.

- [CWG 2561](https://cplusplus.github.io/CWG/issues/2561.html) addresses function pointer conversion for lambdas with explicit object parameters. The original text of [expr.prim.lambda.closure](https://timsong-cpp.github.io/cppwp/n4950/expr.prim.lambda.closure) in N4950 includes those closure types. Starting in C++23 mode, cfcpp applies the [N5050 correction](https://timsong-cpp.github.io/cppwp/n5050/expr.prim.lambda.closure), so a captureless explicit-object lambda has no such conversion. A program can still [take the address of the call operator itself](cases/language/explicit-object-lambda-address.cpp). GCC 14 accepts the [implicit conversion](cases/diagnostics/explicit-object-lambda-conversion.cpp), gives the opposite result in the [non-generic trait check](cases/language/object-this-captureless.cpp), and reports an internal compiler error in the [generic trait check](cases/language/object-this-generic.cpp).
- [A lambda that captures the outer this](cases/language/explicit-object-lambda-this.cpp) does not introduce a new class scope. [The current class in expr.prim.this](https://timsong-cpp.github.io/cppwp/n4950/expr.prim.this) remains the outer class. GCC 14 rejects this program, while Clang 19 and cfcpp both return 42.
- [The default by-value comparison](cases/language/explicit-object-equal-value.cpp) has both arguments as the class itself. [class.compare.default](https://timsong-cpp.github.io/cppwp/n4950/class.compare.default#1) allows this combination. Clang 19 rejects the definition, while GCC 14 and cfcpp both return 42.
- Clang 19 also accepts [capturing lambdas that are object-type-independent](cases/diagnostics/explicit-object-lambda-type.cpp), which differs from the closure type restrictions in [N4950](https://timsong-cpp.github.io/cppwp/n4950/expr.prim.lambda.closure#4). It does not provide a [macro for this feature](cases/language/explicit-object-feature.cpp), and the three CWG 2561-related tests retain their original differences.

### Variable arguments

[Calling conventions and boundary checks](../../docs/varargs.md)document the bidirectional object file comparison, verified types, and VM limitations. [va_start in constant evaluation](cases/diagnostics/varargs-constant.cpp) is rejected in all three versions. GCC 14 in C++20 mode on x86-64 Linux considers its `va_list` to be a non-literal type, first locating the local variable declaration and then the static assertion. The list type in cfcpp can be used for local declarations, with the error located at the line where constant evaluation reaches `va_start`. Since the test matches line by line based on source code markers, this reference result is still recorded as a discrepancy.

### Coroutines

[Coroutine verification](../../docs/coroutines.md)covers the wait and return protocols across three versions, initial and final suspension, allocation and cleanup, exception propagation, recursive handoff, and preconditions for invalid local references and handles. The differences are categorized into two groups.

- GCC 14 also rejects ordinary return statements within coroutines ([before](cases/diagnostics/coroutine-return-before.cpp) or [after](cases/diagnostics/coroutine-return-after.cpp)), [potentially throwing final suspend](cases/diagnostics/coroutine-throwing-final.cpp), [potentially throwing allocation functions](cases/diagnostics/coroutine-alloc-reject.cpp) and [non-static failure hooks](cases/diagnostics/coroutine-alloc-failurehook.cpp). These diagnostics point to the function definition, the ending line, or the promise method declaration, which differ from the source lines specified in the tests.
- [stmt.return.coroutine](https://timsong-cpp.github.io/cppwp/n4950/stmt.return.coroutine) requires the return operation to produce a `void` pure rvalue. [expr.await](https://timsong-cpp.github.io/cppwp/n4950/expr.await) excludes static local object initializers and unevaluated contexts. Both C++20 and C++23 modes in GCC 14 accepted the three counterexamples: [return int](cases/diagnostics/coroutine-return-type.cpp), [static initialization](cases/diagnostics/coroutine-static-init.cpp), and [unevaluated context](cases/diagnostics/coroutine-unevaluated.cpp). Clang 19 rejected the third case but accepted the first two. cfcpp rejected all three cases in accordance with the aforementioned clauses.

### Generators and Memory Resources

- The [move construction and assignment](cases/library/generator-move.cpp) test saves an iterator at the first suspension and continues iteration after ownership transfers. Under the same rule, [self-move](cases/library/generator-self-move.cpp) first move-constructs the by-value parameter and then swaps the two states. [N4950 coro.generator.members](https://timsong-cpp.github.io/cppwp/n4950/coro.generator.members) explicitly preserves iterators into the source generator. Both cases produce `SIGILL` in the GCC 14.2 and libstdc++ 14.2 reference run on x86-64 Linux in C++23 mode at `-O0`. The separate [move construction](cases/library/generator-move-construction.cpp) and [iterator move](cases/library/generator-iterator-move.cpp) cases pass. cfcpp returns 42 for all four cases.
- [The yield_value for ordinary ranges](cases/library/generator-extra-range-noexcept.cpp) is checked for the presence of `noexcept` according to [N4950](https://timsong-cpp.github.io/cppwp/n4950/coro.generator.promise) and [N5050](https://timsong-cpp.github.io/cppwp/n5050/coro.generator.promise) respectively. The accompanying library for GCC 14.2 removed this specification in C++23 mode. cfcpp currently handles this according to the working draft listed for each version.
- [Memory pool options](cases/library/pmr-pool-options.cpp)only verify portable options and their relationship with upstream resources. [mem.res.pool.mem](https://timsong-cpp.github.io/cppwp/n4950/mem.res.pool.mem) allows observed values to be rounded. When `{3, 129}` is set, libstdc++ 14.2 returns `{4, 136}`, libc++ 19 returns `{16, 256}`, and cfcpp returns `{3, 256}`. The specific block count limits and expansion sequences are verified separately using count resources by the [cfcpp strategy regression](../programs/pool_policy.cpp). See also [Verification scope of memory resources](../../docs/memory-resources.md).

### Class template argument deduction for scoped allocators

[The two-layer](cases/library/scoped-allocator-deduction.cpp) and [three-layer](cases/library/scoped-allocator-deduce-three.cpp) test cases respectively check the entire deduced adapter type. [N4861](https://timsong-cpp.github.io/cppwp/n4861/allocator.adaptor), [N4950](https://timsong-cpp.github.io/cppwp/n4950/allocator.adaptor), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/allocator.adaptor) all provide guidance on by-value deduction `OuterAlloc, InnerAllocs...` after the class definition. GCC 14 with libstdc++ failed to deduce the outer type in both C++20 and C++23 modes. In contrast, Clang 19 with libc++ 19 in C++23 mode successfully compiled both cases, and running them returned 42.

### Virtual inheritance

~~~sh
make virtual-bases VIRTUAL_FLAGS='--standard 23 --native'
~~~

The [generator](../virtual_bases.py) fixes a two-level diamond topology and enumerates all 256 combinations of virtual and nonvirtual inheritance on its eight edges. It groups the four paths to the root under [class.mi](https://timsong-cpp.github.io/cppwp/n5050/class.mi), computes construction order independently under [class.base.init](https://timsong-cpp.github.io/cppwp/n5050/class.base.init), and verifies destruction in reverse order. The computation is independent of compiler byte offsets. There are 64, 108, 72, and 12 graphs with one, two, three, and four root subobjects respectively. Each graph also checks reads and writes through different paths, final overriders, and pointer independence after copying. The `build/virtual-bases.json` report records input and tool snapshot digests. The regular clause tests also cover access, exception rollback, RTTI, constant evaluation, type traits, and diagnostics. See the [EDG comparisons](../../docs/edg.md) for reference results.

Members of the same [group that weaken natural alignment](cases/diagnostics/virtual-base-alignas-weak.cpp) are diagnosed as required by [dcl.align](https://timsong-cpp.github.io/cppwp/n4950/dcl.align). On x86-64 Linux, the natural alignment of `int` is 4; Clang 19 and cfcpp reject `alignas(1)`, while GCC 14 accepts it in C++20 and C++23.

## Out-of-class definitions and empty packs

`make conformance-all TEST_FLAGS='--filter "/template-member-|/pack-init-"' ` covers the targets supported across various language versions. It distinguishes between declarations, contexts requiring a complete class, and contexts requiring member definitions, as specified by [temp.inst](https://timsong-cpp.github.io/cppwp/n5050/temp.inst). For static members, it tests scenarios including unreferenced, appearing only in `sizeof`, being evaluated, referenced before definition, and the number of dynamic initializations. Both [empty expression packs](cases/language/pack-init-scalar.cpp) and [empty type packs](cases/language/pack-init-function.cpp) leave parentheses after expansion. [temp.variadic](https://timsong-cpp.github.io/cppwp/n4861/temp.variadic) requires preserving the original syntactic interpretation, separately verifying zero initialization and function declarations.

[The qualified destructor name](cases/language/template-member-qualified-destructor.cpp) is written as `app::X<T>::~X()` outside the namespace. In contrast to [N4861 class.dtor](https://timsong-cpp.github.io/cppwp/n4861/class.dtor), [N4950 basic.lookup.qual](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.qual), and [N5050 basic.lookup.qual](https://timsong-cpp.github.io/cppwp/n5050/basic.lookup.qual), the outer qualified name provides the lookup context for the class template. GCC 14 and EDG 7.0 pass their respective testable versions. Clang 19 emits `-Wdtor-name` in strict mode, and the original test case is retained to track this discrepancy.

[Non-inline volatile static members](cases/diagnostics/template-definition-volatile.cpp)cannot be initialized within the class. [N4861](https://timsong-cpp.github.io/cppwp/n4861/class.static.data), [N4950](https://timsong-cpp.github.io/cppwp/n4950/class.static.data), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/class.static.data) all explicitly restrict this to non-volatile const integral or enumeration types. GCC 14 and EDG 7.0 accepted this example in strict mode, while Clang 19 and cfcpp diagnosed the declaration.

If the lookup result changes due to the completion of a class definition, [N4861 basic.scope.class](https://timsong-cpp.github.io/cppwp/n4861/basic.scope.class#2) and [N5050 class.member.lookup](https://timsong-cpp.github.io/cppwp/n5050/class.member.lookup#6) permit non-diagnosis. The relevant policy is only tested for translation behavior in [Source.test_delayed_member_lookup](../frontend.py) and does not execute such programs. See also [EDG's on-demand instantiation contrast](../../docs/edg.md).
