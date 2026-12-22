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
- `make test` also tests the detector itself and runs clause tests for the VM and build machine targets.
- `make conformance-all` Select all seven targets. Optional tools include lld, QEMU user, and the Python Unicorn package. The no-syscall use cases for Windows and Darwin run only on CPU simulators and cannot prove the availability of system loaders, SDKs, or actual system calls.
- `make conformance-strict` accepts only all PASS. Use `TEST_FLAGS='--targets all'` to extend to all targets. Normal mode allows precisely registered XFAIL and explicit SKIP, so that other regressions can be detected while unimplemented features remain.
- `build/conformance.json` and `build/conformance.xml` are the machine report and the JUnit report, respectively. The full-target and strict-mode outputs are written to the `matrix` and `strict` files in the same directory. Each JSON record includes the draft, clause tag, number, original link, test case summary, target, optimization level, and observations. Different configurations reuse the same source code, so counts must distinguish between the number of unique test cases and the number of runs.

On each run, the compiler, tools, target standard library, and test cases are first copied to an independent temporary directory, and the integrity of the files under test and the parsed metadata is verified by checking that their digests match, after which concurrent tasks are started. Rebuilds during execution do not replace the files used in that round. The `snapshot_sha256` in the JSON records the digests of the tools, standard library directory, test case directory, clause index, and known gaps table. Directory digests are computed by sorting relative paths and sequentially appending the UTF-8 path, a zero byte, and the raw SHA-256 bytes of the corresponding file. The system linker, simulator, and reference compiler are provided by the execution environment.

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

Each error test case is permitted only one `// cf-fail` marker. Semantic diagnostic numbers are an engineering convention of cfcpp. The standard requires at least one diagnostic for non-well-formed programs that are diagnosable, while the specific wording, numbering, and severity are implementation-defined. Do not treat non-well-formed programs that do not require a diagnostic as mandatory error cases. For unspecified results, assert only the properties common to all permitted outcomes. When implementation-defined behavior is involved, the implementation model must be specified in the test case.

The intensity of VM checks is part of this project's execution policy. Undefined behavior has no portable runtime result under the C++ standard. Such cases are not sent to the native backend for execution or handed to the reference compiler. Erroneous behavior in C++26 is counted separately. Well-defined cases can request differential verification via `--reference g++`, and are explicitly skipped if the language macros of the selected compiler do not reach the draft values. Diagnostic numbers from the reference compiler are not included in the comparison. Discrepancies must be judged against the standard clauses, and automatically rewriting expected results based on the output of any compiler is prohibited.

## Reproducible floating-point differential tests

`python3 tests/float_diff.py --reference g++ --count 8192 --seed 314159\` On the build machine, generate reference outputs and cfcpp O0 and O2 outputs from the same C++23 program. The inputs include a finite set of IEEE 754 binary32 and binary64 bit patterns, covering positive and negative zero, the smallest and largest finite numbers, subnormal numbers, and boundaries of adjacent binary exponents, along with random samples using a fixed seed. Each input checks ten format fields. The script verifies the total number of lines and fields, and prints the mismatched bit patterns, formats, and results from both sides. This differential result is counted separately from clause test cases to avoid treating repeated random sampling as clause coverage.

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

When using `run`, explicitly specify a `result` from 0 to 255, with the default requirement that both stdout and stderr are empty. Write `hosted = true` when a host library is required. Test compilation or execution exceptions, timeouts, invalid JSON, error diagnostics, and mismatched outputs all result in failure. The test framework executes the programs in the test cases, and it is advisable to run trusted cases in an isolated test environment.

Known implementation gaps are stored in [gaps.toml](gaps.toml). Records must specify the test case, version, phase, diagnostic number, diagnostic feature, and the reason for non-implementation. A failure that does not match a record still fails. If a test case unexpectedly passes, it returns XPASS and causes the test command to fail; after verifying the behavior, delete or narrow the record. Crashes and validator failures cannot be masked by records. Strict mode returns failure for both SKIP and XFAIL.

[clauses.tsv](clauses.tsv) stores only the labels, numbers, and source summaries for each version's directory. You can verify them online using `python3 scripts/clauses.py --check` or read offline snapshots named `n4861-index.html` etc. using `--cache DIR`. The label count includes parent headings and appendices. The number of clauses referenced in tests cannot be converted into a percentage of standard implementation. Routine tests do not access the network.
