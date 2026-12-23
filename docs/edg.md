# EDG comparison test

[EDG](https://github.com/edgcpp/compiler) is an optional external reference implementation licensed under the [Apache 2.0 with LLVM Exception](https://github.com/edgcpp/compiler/blob/5f9fcbce53aa90a5e15fc6aefbf9d978f78c9976/LICENSE.txt). The build, installation, and compilation processes of cfcpp do not depend on EDG. The following commands use the public source code of EDG 7.0 on x86-64 Linux, with the source directory, build tree, and reference runtime all located outside the cfcpp repository.

## Build once

Git, CMake, Ninja, Python 3, and GCC are required. First, build cfcpp in the cfcpp root directory, then configure it according to the EDG [build instructions](https://github.com/edgcpp/compiler/blob/5f9fcbce53aa90a5e15fc6aefbf9d978f78c9976/BUILD.md). Select only the local runtime library here. The test suite in the reference repository is large, so reserve at least 6 GiB of space.

~~~sh
make -j4
export EDG_SRC="$PWD/../edg-src"
export EDG_BUILD="$PWD/../edg-build"
git init "$EDG_SRC"
git -C "$EDG_SRC" remote add origin https://github.com/edgcpp/compiler.git
git -C "$EDG_SRC" fetch --depth=1 origin 5f9fcbce53aa90a5e15fc6aefbf9d978f78c9976
git -C "$EDG_SRC" checkout --detach FETCH_HEAD
(
  cd "$EDG_SRC" &&
  cmake --preset linux-gcc-release -B "$EDG_BUILD" \
    -DCMAKE_CXX_FLAGS_RELEASE='-O1 -DNDEBUG' \
    -DEDG_CPP_RT_LIBS=linux_x86_64 \
    -DEDG_BASE="$EDG_SRC/bases/docker/dev-env/gcc" \
    -DEDG_BUILD_IDENTIFIER="$(git rev-parse --short HEAD)" &&
  cmake --build "$EDG_BUILD" -j3
)
. "$EDG_BUILD/environment.sh"
"$CPFE" --version
~~~

## Strict ISO mode

Start with a set of immediate function test cases that do not depend on system headers. In the command, `cpfe` performs only front-end translation, while `eccp` also invokes EDG's own C code generator and an external C toolchain to execute programs with deterministic behavior. Both modes read the same set of [draft clause test cases](../tests/conformance/README.md).

~~~sh
unset EDG_USE_SYSTEM_HEADERS
python3 tests/conformance/run.py --reference "$CPFE" --reference-only \
  --json build/edg-strict.json --junit build/edg-strict.xml

python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/eccp" \
  --targets vm,host --filter 'consteval-|immediate-' \
  --json build/edg-consteval.json --junit build/edg-consteval.xml
~~~

- `--reference` distinguishes `cpfe`, `eccp`, and the GNU-style driver by executable file name. When using renamed programs or wrapper scripts, you can explicitly pass `--reference-kind edg`, `edg-run`, or `gnu`. `eccp` can also specify `--reference-kind edg` to perform translation only.
- `--reference-only` Reuses the same test case snapshot and target information, scheduling only the reference project. By default, cfcpp is tested simultaneously. Reference differences are recorded in `role=reference`, and any difference causes the entire command to return a non-zero exit code. See `by.role` and `by.engine` for details.
- The execution class test case for `edg-frontend` only checks translation, with `expect.translation` set to `accepted`. `edg-native` verifies the return value and the two output streams. During diagnostics, it checks the file, line number, and exit code of the main error, preserving the EDG diagnostic number. EDG descriptions, warnings, and compiler failures do not satisfy the expected error diagnostics. EDG reports the `#error` instruction with exit code 4 and `#35`.
- Each compilation is performed in an independent directory. Cases are explicitly skipped when reference headers are missing, module mapping is not implemented, the language macro is too low, or library features are insufficient. VM-specific test cases are never sent to external reference implementations. `future` There is no reference implementation.
- Strict mode `cpfe` relies on predefined macros in `EDG_BASE`. It does not provide a general standard library, so directly comparing use cases that depend on standard headers will result in a large number of skips.

## Template instantiation options

The EDG [command-line documentation](https://github.com/edgcpp/compiler/blob/5f9fcbce53aa90a5e15fc6aefbf9d978f78c9976/doc/source/ext_intf.rst) lists the default instantiation mode for external templates as `none`. When running `cpfe --no_code_gen` alone, a called non-inline member template may still have its function body completely unchecked. Ordinary functions, uninstantiated classes, and called functions should be tested separately.

When translating only, the driver passes `--instantiate used --no_code_gen`. This approach checks the invoked templates while preserving the deferred instantiation of uninvoked members in class templates. The `edg_translation_flags` in the JSON records this set of automatically added parameters. Explicitly specifying `--reference-arg=-tnone` reproduces the old default behavior. During actual compilation and linking, `eccp` still manages its own instantiation process. This option does not change cfcpp or its test expectations.

~~~sh
python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/cpfe" \
  --reference-only --filter 'template-member-|pack-init-' \
  --json build/edg-members.json
~~~

## Pairing with the system libstdc++

Use the officially provided `edg-scrape-compiler` to obtain the local header directory and version. The following configuration indicates that EDG is in GNU-compatible ISO mode and records it as `reference_dialect=strict_gnu`. It has different extensions and version macros compared to the strict mode above.

~~~sh
(
  export PATH="$EDG_SRC/dev_tools/bin:$PATH"
  export EDG_USE_SYSTEM_HEADERS=1
  export EDG_GCC_INCL_SCRAPE="$(edg-scrape-compiler gcc --lang c++ includes)"
  export EDG_GCC_CINCL_SCRAPE="$(edg-scrape-compiler gcc --lang c includes)"
  export EDG_GCC_VER_SCRAPE="$(edg-scrape-compiler gcc version)"
  python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/eccp" \
    --reference-arg=--g++ --filter 'source-location-|scoped-allocator-' \
    --json build/edg-library.json --junit build/edg-library.xml
)
~~~

Under the GCC 14.2 header environment, the `--c++26` preprocessing probe for this configuration returns `202400L`, which is lower than the `202603L` in N5050, so it is not included in the C++26 pass count. In strict mode, the same version of EDG returns `202603L`. The report includes the actual macros, version lines, the SHA-256 of the entry file, and an identifiable `cpfe` digest from the same directory. System headers and the runtime library are still provided by the external environment.

## Runtime Signals and Diagnostic Locations

Record `ERROR` when the reference compiler process exits due to a signal. After a successful translation, if the program expected to return normally receives a signal, record `FAIL`, where `phase` in the JSON is `reference-execute`, `code` takes forms such as `signal.6`, and `detail` provides the available signal names and standard error. Do not apply the subprocess exit convention to signed integers returned directly by the VM.

In the Linux GNU compatibility configuration, an [invalid character beyond the effective bitset digits](../tests/conformance/cases/library/bitset-tail.cpp) makes EDG 7.0 and GCC 14.2 both return 1 with the same libstdc++ version. Clang 19 with libc++ 19 returns the expected 42. [N4950 bitset.cons paragraph 7](https://timsong-cpp.github.io/cppwp/n4950/bitset.cons#7) requires checking all `rlen` characters. With mixed runtimes, some programs that require a library function to throw trigger `SIGABRT`, such as the [invalid digit case](../tests/conformance/cases/library/bitset-invalid.cpp). Evaluate translation results, library behavior, and exception propagation across runtimes separately.

[Allocator type mismatch](../tests/conformance/cases/diagnostics/text-allocator-type.cpp)causes a `#2784`static assertion failure within the EDG target library header, with the user line appearing in the instantiation context. The tester strictly requires the primary diagnostic location, preserving such location differences. When verifying whether the source program successfully passes translation, the original diagnostics should be checked.

## Discrepancy review

- [Immediate conversion constructors](../tests/conformance/cases/diagnostics/immediate-class.cpp)take ordinary function parameters. According to [N4861](https://timsong-cpp.github.io/cppwp/n4861/expr.const), [N4950](https://timsong-cpp.github.io/cppwp/n4950/expr.const), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/expr.const.imm), the implicit call here must also be constant-evaluated. None of the three strict modes in the aforementioned EDG version reported an error.
- Starting with C++23, if a default member initializer contains an expression that requires immediate evaluation, the [entire aggregate initialization](../tests/conformance/cases/language/consteval-aggregate.cpp) requires immediate evaluation. When the previous member is 21, both EDG and cfcpp produce a runtime result of 42. GCC 14 and Clang 19 reject this example. [When the previous member comes from a runtime parameter](../tests/conformance/cases/diagnostics/consteval-aggregate-runtime.cpp), cfcpp rejects it, while EDG does not report the required diagnostic in either C++23 or C++26.
- The primary diagnostic location for the same program may vary; for example, when [reads an uninitialized bit field](../tests/conformance/cases/diagnostics/bit-field-uninitialized.cpp), EDG places the primary error at the static assertion, while the specific read only generates a note. The report preserves this difference in localization, and it cannot be used to conclude that EDG accepted the input.
- When comparing, it is necessary to distinguish the effects of the external frontend and header files. `eccp --strict` Using the bundled `compare.stdh`, the [`0 > strong_ordering::less`](../tests/conformance/cases/library/compare-zero-strong.cpp) assertions fail in all three versions. In the C++20 and 23 combinations of `--g++ --strict_gnu` with GCC 14.2 headers, this example along with the weak ordering and partial ordering examples pass. However, [array middle element determines order](../tests/conformance/cases/language/compare-middle.cpp) fails in both configurations. This example directly compares category values without using reverse zero comparison. The rules are defined in [cmp.strongord](https://timsong-cpp.github.io/cppwp/n5050/cmp.strongord) and [class.spaceship](https://timsong-cpp.github.io/cppwp/n5050/class.spaceship).
- [A local variable destructor throws an exception interrupting the return](../tests/conformance/cases/language/unwind-returnobj.cpp)No header files are required. [N4861](https://timsong-cpp.github.io/cppwp/n4861/except.ctor#2), [N4950](https://timsong-cpp.github.io/cppwp/n4950/except.ctor#2), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/except.ctor#2) all require the destruction of the constructed return object. This example should return `40 + 2`. Both EDG configurations returned 40 in the tested versions. [Ordering test with multiple local objects](../tests/conformance/cases/language/unwind-order.cpp)Using the ordering from the example attached to the same section, several reference implementations differ from this order.

The following command can be used to independently verify this set of differences. When replacing with the GNU-compatible configuration from the previous section, retain the same filter expression and test files.

~~~sh
python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/eccp" \
  --targets vm,host --levels 0,2 \
  --filter 'language/(compare-eval|comparison-short-circuit|default-array-comparison|reverse-comparison|unwind-(aggtemp|heaparr|order|returnobj|returntemp))$|compare-middle|compare-zero-' \
  --json build/edg-ordering-unwind.json --junit build/edg-ordering-unwind.xml
~~~

## Class template instantiation timing and RTTI

In the EDG 7.0 strict mode of commit `5f9fcbce53aa90a5e15fc6aefbf9d978f78c9976`, the following comparison separates contexts that require a complete class for the first time from the syntax for polymorphic base classes. In each example, a derived object is passed as a base class reference or pointer, with the expectation of retrieving the derived class type using `typeid`.

| Translation unit | cfcpp VM and Linux x86-64 | EDG `eccp` |
|---|---|---|
| [Ordinary class](../tests/conformance/cases/language/rtti-demand-ordinary.cpp) | 42 | 42 |
| [The template first queries the size](../tests/conformance/cases/language/rtti-demand-size.cpp) | 42 | 42 |
| [First define the derived class](../tests/conformance/cases/language/rtti-demand-derived.cpp) | 42 | 42 |
| [first used in typeid, virtual destructor](../tests/conformance/cases/language/template-demand-typeid-glvalue.cpp) | 42 | 1 |
| [Use a regular virtual function](../tests/conformance/cases/language/rtti-demand-method.cpp) | 42 | 1 |
| [Dereferencing a pointer](../tests/conformance/cases/language/rtti-demand-indirect.cpp) | 42 | 1 |

The results for the C++20, 23, and 26 configurations are all as listed in the table. [temp.inst](https://timsong-cpp.github.io/cppwp/n5050/temp.inst#2) requires the instantiation of the corresponding class when completeness affects semantics, while [expr.typeid](https://timsong-cpp.github.io/cppwp/n5050/expr.typeid) requires the type of the most derived object referred to by a polymorphic class glvalue. A return value of 1 indicates that the execution classified it as a base class. This discrepancy can be verified using the following command, with all failures retained in the reference column.

~~~sh
python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/eccp" \
  --targets vm,host --levels 0,2 \
  --filter 'rtti-demand-|template-demand-typeid-glvalue' \
  --json build/edg-typeid.json --junit build/edg-typeid.xml
~~~

## Virtual inheritance

~~~sh
python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/eccp" \\
  --reference-only --filter '/virtual-base-' \\
  --json build/edg-virtual-bases.json --junit build/edg-virtual-bases.xml
~~~

In the strict mode of the aforementioned EDG version, 107 source files yielded 300 observations. Of these, 283 matched the test expectations, 7 were skipped due to the absence of `<type_traits>` or `<version>`, and 10 exhibited discrepancies.

* [Destructors](../tests/conformance/cases/diagnostics/virtual-base-constexpr-destructor.cpp) were accepted by EDG in both C++20 and C++23. [N4861](https://timsong-cpp.github.io/cppwp/n4861/dcl.constexpr) and [N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.constexpr) impose restrictions on classes with virtual bases. cfcpp rejects these two declarations.
* The aforementioned restrictions have been removed in [N5050](https://timsong-cpp.github.io/cppwp/n5050/dcl.constexpr). C++26 includes five positive examples checking construction, dispatch, diamond sharing, address equality, and global constant initialization. EDG rejects these programs. See [shared subobject](../tests/conformance/cases/language/virtual-base-constexpr-identity.cpp) for examples.
* [The absence of a default constructor](../tests/conformance/cases/diagnostics/virtual-base-no-default.cpp) is rejected by both compilers in all three versions. EDG locates the primary error at the derived class declaration, with a note pointing to the line of the marked object definition. Since the checker requires the primary error line to match, all three cases are still counted as differences. This line number requirement originates from the project's diagnostic tests, as the standard does not specify that diagnostics should point to this line.

## Nested mutable subobjects

[The original test case](../tests/conformance/cases/diagnostics/const-object-read-nested.cpp)performs an lvalue-to-rvalue conversion on an object whose lifetime began before constant evaluation. According to [N4950 expr.const](https://timsong-cpp.github.io/cppwp/n4950/expr.const)and [N5050 expr.const.core](https://timsong-cpp.github.io/cppwp/n5050/expr.const.core), `mutable`the subobject does not satisfy the constant read condition here. Even if the object was previously zero-initialized, it may subsequently be legally modified.

~~~cpp
struct X { int n; mutable int m; };
struct W { X a[2]; };
constexpr W w{};
static_assert(w.a[1].m == 0);
~~~

On Linux x86-64, compile the variants in the table below item by item using C++23 strict mode. All assertions compare the listed expressions with 0, where "accepted" in the table indicates that no diagnostic is issued.

| Declaration | Read | EDG 7.0 | GCC 14 | Clang 19 | cfcpp |
|---|---|---|---|---|---|
| `constexpr X x{};` | `x.m` | Reject | Reject | Reject | Reject |
| `constexpr X a[2]{};` | `a[1].m` | Accept | Accept | Reject | Reject |
| `constexpr W w{};` | `w.a[1].m` | Accept | Accept | Reject | Reject |
| `constexpr W w{{{0,0},{0,0}}};` | `w.a[1].m` | Reject | Reject | Reject | Reject |
| `constexpr W w{};` | `w.a[1].n` | Accept | Accept | Accept | Accept |

Run the same-group clause tests using `--filter '/const-object-'`. In EDG strict mode, three discrepancies were observed out of 123 observations across 41 source files, all originating from the third row of the table above and corresponding to C++20, 23, and 26 respectively. Additionally, six out-of-bounds write test cases are executed only in the check VM.

## Anonymous union

Re-verify in strict mode using `eccp` on the fixed EDG 7.0 commit, comparing only the translated diagnostic test cases and the execution of defined programs, while excluding the seven VM trap test cases from being run on external compilers.

```sh
python3 tests/conformance/run.py --reference /path/to/edg-build/bin/eccp \
  --reference-only --filter anonymous-union- --json build/edg-union.json
```

Across 61 source files on applicable versions, there are 179 items in total, of which 163 meet expectations, 4 are skipped due to missing standard headers or feature macros, and 12 require explanation.

* [Non-public members](../tests/conformance/cases/diagnostics/anonymous-union-private.cpp) and [member functions](../tests/conformance/cases/diagnostics/anonymous-union-method.cpp) are both rejected by EDG. EDG locates the primary error at the union declaration, whereas the test requires it to be located at the member declaration, involving 6 items.
* EDG still requires `static` inside a [namespace with internal linkage](../tests/conformance/cases/language/anonymous-union-internal.cpp) in three cases. See the external linkage requirement in [class.union.anon](https://timsong-cpp.github.io/cppwp/n5050/class.union.anon#2).
* EDG accepts [closure types](../tests/conformance/cases/diagnostics/anonymous-union-closure.cpp) in default member initializers in all three editions. N4861 and N4950 prohibit nested types. N5050 [class.union.anon](https://timsong-cpp.github.io/cppwp/n5050/class.union.anon#1) explicitly lists closure types.

EDG accepts the [assertion that two member pointers to different variants are equal](../tests/conformance/cases/language/anonymous-union-member-equality.cpp). In C++23 mode GCC 14 accepts it and Clang 19 rejects it. The assertion follows [expr.eq](https://timsong-cpp.github.io/cppwp/n5050/expr.eq#4.5).

## Out-of-class definitions and static members

The following commands compare [out-of-class definitions of](../src/front/member_definition.cpp), in-class static initialization, nested classes, and conversion function templates. EDG 7.0 uses the fixed commit and strict mode described above.

~~~sh
python3 tests/conformance/run.py --reference "$EDG_BUILD/bin/eccp" \
  --reference-only --filter '/template-definition-' \
  --json build/edg-template-definitions.json
~~~

85 source files produce 254 comparisons under the applicable standard versions, with 236 passing and the following six test cases exhibiting one discrepancy each across the three versions.

| Use cases | The results of EDG 7.0 | Expected basis |
| --- | --- | --- |
| [Unused inline static members](../tests/conformance/cases/language/template-definition-inline-unused.cpp) and [constexpr members](../tests/conformance/cases/language/template-definition-constexpr-unused.cpp) | The check for `T::value` was performed when completing the class specialization, and an error was reported at `T = int`. | Declaration only, no initializer referenced |
| [Incrementing the count](../tests/conformance/cases/language/template-definition-inline-once.cpp) and the [default constructor](../tests/conformance/cases/language/template-definition-unused-constructor.cpp) | Returns 44 | Static members that use only `X<int>` should have both the counter and member values equal to 1, returning 42 |
| [Outer constraint lost](../tests/conformance/cases/diagnostics/template-definition-outer-constraint.cpp) | No expected error was generated. | [temp.class](https://timsong-cpp.github.io/cppwp/n5050/temp.class#3) specifies that the outer template-head shall be [equivalent](https://timsong-cpp.github.io/cppwp/n5050/temp.over.link) |
| [volatile in-class initializer](../tests/conformance/cases/diagnostics/template-definition-volatile.cpp) | No expected error was generated. | [class.static.data](https://timsong-cpp.github.io/cppwp/n5050/class.static.data) The permitted non-inline in-class constant initializers for static data members must be non-volatile. |

[N4861](https://timsong-cpp.github.io/cppwp/n4861/temp.inst), [N4950](https://timsong-cpp.github.io/cppwp/n4950/temp.inst), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/temp.inst#4) all stipulate that initialization and the corresponding side effects occur only when the member is used in a manner that requires a static data member definition. All four runtime test cases return 42 in C++23 strict mode on both GCC 14 and Clang 19. These results describe only the actual configurations of these compilers and cannot be generalized to other products using the EDG frontend.

## List comprehensions and destructors

Using `eccp` strict mode as per `--filter /destructor-demand-`, 39 source files yielded 117 expected results across three versions. The test cases include [querying layout only](../tests/conformance/cases/language/destructor-demand-size-only.cpp), [subobject destructors depending on the outer class](../tests/conformance/cases/language/destructor-demand-enclosing-member.cpp), and [destructors that need to be instantiated in a delete expression](../tests/conformance/cases/diagnostics/destructor-demand-invalid-del.cpp).

Following `--filter /guide-list-` plus `--reference-arg=--g++` and using the system header file environment described above, 28 source files yield 50 passes and 6 differences under C++20 and 23, with an additional 28 C++26 skips. The differences originate from the following three programs, each appearing once in both versions.

* EDG 7.0 rejects list deduction with [const lvalue reference](../tests/conformance/cases/language/guide-list-const-list-reference.cpp) and [rvalue reference](../tests/conformance/cases/language/guide-list-rvalue-list.cpp) parameters and reports that it cannot deduce the class template arguments. The [N5050 definition](https://timsong-cpp.github.io/cppwp/n5050/dcl.init.list#2) permits the first parameter to be a reference to cv `std::initializer_list<E>` and requires default arguments for all remaining parameters. [List overload resolution](https://timsong-cpp.github.io/cppwp/n5050/over.match.list) first treats the list as a single argument.
* EDG selects the [volatile-qualified overload](../tests/conformance/cases/language/guide-list-volatile.cpp) and then reports a reference binding error. Under [over.ics.list](https://timsong-cpp.github.io/cppwp/n5050/over.ics.list) and [dcl.init.ref](https://timsong-cpp.github.io/cppwp/n5050/dcl.init.ref), the temporary cannot bind to a `const volatile` lvalue reference. The scalar overload is viable.

Re-verified three cases using Clang 19 with libc++ 19, `-pedantic-errors -Wno-braced-scalar-init` under C++20 and C++23, with all six runs returning 42. The tests still retain the EDG diagnostics and the standard modes used by each implementation.

## Destruction, Aggregate Initialization, and Shared Arrays

EDG passed 114 checks across its three strict modes for the [`destructor-use` new cases](../tests/conformance/cases/language/destructor-use-array-new.cpp). The suite ran the 27 programs with defined behavior and required a diagnostic at the marked location for each of the remaining 11. Another 44 programs covering [class list overloads](../tests/conformance/cases/language/list-class-arity.cpp) and [aggregate overloads](../tests/conformance/cases/diagnostics/list-aggregate-designator-order.cpp) added 132 passes across those modes. Each case was compiled independently.

Extending the existing destructor and shared pointer test cases, the following five differences are observed in C++20 and C++23 modes with GCC 14 and libstdc++ 14. When comparing against Clang 19, libc++ 19 is used instead. The EDG strict configuration lacks `<memory>`, and three library tests are skipped under this configuration.

| Use cases | Drafts and Observations |
|---|---|
| [Aggregate elements within a scalar new](../tests/conformance/cases/diagnostics/destructor-use-deleted-aggregate.cpp) | [N4861 dcl.init.aggr](https://timsong-cpp.github.io/cppwp/n4861/dcl.init.aggr#8) requires checking the destructor of class-type elements from the context of the initialization. GCC accepted an example where the destructor is deleted, while EDG, Clang, and cfcpp diagnosed it. |
| [Default member initializers for unions](../tests/conformance/cases/diagnostics/dtor-union-initializer.cpp) | [N4861](https://timsong-cpp.github.io/cppwp/n4861/dcl.init#7) and [N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.init.general#8) allow constant default initialization for unions with one default member initializer. EDG and cfcpp accept this, while GCC and Clang reject it. Additionally, per [N5050 class.dtor](https://timsong-cpp.github.io/cppwp/n5050/class.dtor#7), the impact of non-trivial default constructors on default destructors is checked. In this case, cfcpp issues a diagnostic, whereas EDG in strict mode does not. |
| [Array construction failed](../tests/conformance/cases/library/shared-alloc-rollback.cpp) | [N4950 util.smartptr.shared.create](https://timsong-cpp.github.io/cppwp/n4950/util.smartptr.shared.create#7.10) requires reverse-order cleanup. For the input where the third construction fails, cfcpp and libc++ record the destruction order `2, 1`, while libstdc++ records `1, 2`. All three reset the allocation count to zero. |
| [Constant array elements](../tests/conformance/cases/library/shared-array-const.cpp) | [The overload for bounded arrays](https://timsong-cpp.github.io/cppwp/n4950/util.smartptr.shared.create#21) only requires the type to be `U[N]`, allowing `U` to be `const int`. Both reference libraries report an error when instantiating `make_shared<const int[2]>(21)`. cfcpp obtains two read-only elements, both with the value 21. |
| [Non-callable deleter](../tests/conformance/cases/library/shared-deleter-constraints.cpp) | [N4861 util.smartptr.shared.const](https://timsong-cpp.github.io/cppwp/n4861/util.smartptr.shared.const#9) requires `d(p)` to be valid. The type traits of cfcpp and libc++ exclude this constructor, whereas libstdc++ still reports it as constructible in the same check. |

These conclusions are limited to the aforementioned versions and inputs. At runtime, `--filter` can be set to `'/destructor-use-|/dtor-union-initializer|/shared-(alloc-rollback|array-const|deleter-constraints)'`.
