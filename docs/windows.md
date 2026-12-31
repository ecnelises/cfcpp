# Windows on x64

The default `cfcpp` target on an x64 Windows host is
`x86_64-windows-gnu`, including when MSVC built the compiler.
`cfcpp-cl` selects `x86_64-windows-msvc`. Both use LLP64, two-byte
`wchar_t`, COFF objects and PE32+ executables. Choose one C++ ABI for the
program and its libraries.

| Target | Accepted spellings | ABI in `--list-targets --json` |
| --- | --- | --- |
| `x86_64-windows-gnu` | `x86_64-w64-mingw32`, `x86_64-w64-windows-gnu`, `x86_64-pc-windows-gnu` | `mingw-ucrt` |
| `x86_64-windows-msvc` | `x86_64-pc-windows-msvc` | `msvc-ucrt` |

A command that specifies the former name `x86_64-windows` fails with
`E.driver.target.abi`. Set `--target=x86_64-windows-gnu` to preserve the
original profile. The version report, target list and newly written files
use explicit names. Readers still recognize the former name in IR, module
and ODR files as the GNU profile. MSVC-profile compilations reject those
files. Earlier measurements below use the current names for the same ABIs.
The GNU profile has MinGW-w64 and UCRT conventions. Interoperation with
arbitrary MinGW C++ libraries remains unverified.

Both define `_WIN32` and `_WIN64`. The first defines `__MINGW32__` and
`__MINGW64__`. The second defines `__CFCPP_MSVC_ABI__`, `_M_X64`,
`_M_AMD64` and `_MSVC_LANG`. The compiler identifies itself with
`__CFCPP__` and leaves `_MSC_VER` undefined. Select the same target
for each translation unit and the link.

## Driver options

In x64 Developer PowerShell, either pair of commands compiles and links
the same C++23 program using the shared Microsoft runtime.

```powershell
$bin = (Resolve-Path build-win/bin).Path
& "$bin/cfcpp" --target=x86_64-windows-msvc -std=c++23 -O2 -c examples/records.cpp -o build-win/records.obj
& "$bin/cfcpp" --target=x86_64-windows-msvc build-win/records.obj -o build-win/records.exe

& "$bin/cfcpp-cl" /nologo /std:c++23preview /MD /EHsc /O2 /c examples/records.cpp /Fobuild-win/records.obj
& "$bin/cfcpp-cl" /nologo build-win/records.obj /Febuild-win/records.exe
```

Use `cfcpp --driver-mode=cl` with the mode switch first to get the same
parser as `cfcpp-cl`. The ordinary driver interprets slash-prefixed paths
as filenames except for the two [CMake link options](#building-a-cmake-project)
below. The target selects layout, mangling and runtime conventions.
The driver mode selects the command syntax.

| Purpose | Ordinary driver | CL mode |
| --- | --- | --- |
| Language | `-std=c++20`, `-std=c++23`, `-std=c++26` | `/std:c++20`, `/std:c++23preview`, `/std:c++latest` |
| Optimization | `-O0`, `-O1`, `-O2` | `/Od`, `/O1`, `/O2` |
| Includes and macros | `-I`, `-isystem`, `-D`, `-U` | `/I`, `/external:I`, `/D`, `/U` |
| Forced includes | `-include file`, `--include=file` | `/FIfile`, `/FI file` |
| Check or preprocess | `-fsyntax-only`, `-E` | `/Zs`, `/E`, `/EP` |
| Objects and programs | `-c -o file.obj`, `-o file.exe` | `/c /Fofile.obj`, `/Fefile.exe` |
| COFF sections | `-ffunction-sections`, `-fdata-sections` | `/Gy`, `/Gw` |
| Linker section removal | `-Wl,--gc-sections`, `-Wl,--no-gc-sections` | `/link /OPT:REF`, `/link /OPT:NOREF` |
| Shared libraries | `-shared`, `--implib=file.lib` | `/LD`, `/link /IMPLIB:file.lib` |
| Dependencies | `-M`, `-MM`, `-MD`, `-MMD`, `-MF`, `-MT`, `-MQ`, `-MP` | `/showIncludes` |

Supply multiple forced includes in the order they should be read.
The preprocessor applies command-line macros before reading the headers.
The ordinary driver starts relative lookup in the working directory.
CL mode starts next to the primary source file. The headers participate
in dependency reporting. A header unit has its own preprocessing context
and does not replay the primary source's prefix.

The ordinary driver also accepts `-std=c++2a`, `-std=c++2b` and
`-x c++`. With multiple sources `-c` and `-S` produce separate outputs.
CL mode accepts an existing output directory with a trailing separator
after `/Fo`. Use `/Fo` with `/c` and `/Fe` when linking. Supply
`/link` options last. The subset includes `/OUT`, `/LIBPATH`,
`/IMPLIB`, `/STACK`, `/MACHINE:X64`, `/INCREMENTAL:NO`, `/OPT:REF`,
`/OPT:NOREF` and `/DLL`.

CL mode enables `-fms-extensions` and searches directories from `INCLUDE`
after the target headers on Windows unless `/X`, `-nostdinc` or a sysroot
is in use. `/TP` treats C inputs as C++. The shared CRT, exceptions and
RTTI are on by default. Accepted flags such as `/MD`, `/EHsc`, `/GR`,
`/permissive-`, `/utf-8` and `/Zc:__cplusplus` use cfcpp's existing
behavior. `/std:c++latest` selects cfcpp's C++26 working draft.
Use `/w` or `/W0` in CL mode and `-w` in GCC-style invocations to silence
warning output. Errors still fail compilation. JSON checks retain their
warning counts and the preprocessor audit retains the warnings.
The flags do not promise identical optimizer passes, diagnostics,
preprocessor text or exception handling. Use of `/MT`, `/MDd`, `/TC`,
`/GR-`, `/Zi`, `/W4` or `/WX` produces a diagnostic.

A hosted standalone object for `x86_64-windows-msvc` carries the driver's
shared CRT and system default libraries in COFF `.drectve`. This also
works when cl receives only cfcpp objects or static archives and has
no source to compile. CL mode accepts `/Zl` to omit those library records
and defines `_VC_NODEFAULTLIB` as 1. Explicit exports are retained. Pass
the required libraries when linking such objects separately. The final
cfcpp link still selects its own runtime unless `-nostdlib` is requested.
GNU Windows, freestanding objects and raw CFIR code generation receive
no automatic MSVC library directives.

With either x64 profile, `-Ldir` adds a library search directory. For a
stem such as `-lexample`, the MSVC profile requests `example.lib` and
the GNU profile requests `libexample.a`. Both preserve explicit archive
names such as `-lshlwapi.lib`, `-lfoo.a` and the exact-file spelling
`-l:example.lib`. Pass paths containing directories as ordinary inputs.

On Windows, `-fms-extensions` permits explicit pointer casts to narrower
non-boolean integers, including the conversions in SDK `basetsd.h`.
The ordinary driver rejects those conversions by default. The extension
does not implement cl's truncation warnings.

Windows x64 also accepts the native `__nullptr` keyword. The frontend
shares its type model and overload checks with the public type intrinsics
listed in [type_intrinsic.hpp](../src/front/type_intrinsic.hpp), including
`__is_constructible`, `__is_convertible_to` and `__underlying_type`. The
parser recognizes these predicates in requires-clauses, and
`__has_builtin` uses the same list. Support varies by spelling across
compilers. Do not infer the presence of a vendor's entire intrinsic set.

[The interoperability test](../tests/msvc.py) compiles one file of
type and constraint queries and a separate [cstddef client](../tests/abi/msvc_cstddef.cpp)
with both compilers. For the second client, `-nostdinc` followed by
`-isystem` for each developer-shell `INCLUDE` directory selects Microsoft's
headers. Both compilers ran the program using `std::byte`, `offsetof`
and native null pointer overloads. A [type traits and concepts client](../tests/abi/msvc_traits.cpp)
also exercises the installed MSVC 14.52 and UCRT headers without defining
vendor identity macros. In Windows x64 extension mode the parser accepts
static call and subscript operators in C++20, as used by this library.
The public `__builtin_bit_cast` uses the same representation checks as
the cfcpp library spelling. The Microsoft member relationship intrinsics
take explicit class arguments, which must match their member pointers.

The [utility](../tests/abi/msvc_utility.cpp), [compare](../tests/abi/msvc_compare.cpp)
and [tuple](../tests/abi/msvc_tuple.cpp) programs use those same installed
headers. Each returned 42 under both compilers in three language modes and
at two optimization levels. These clients exercise macro-safe declarations,
pack expansion, tuple construction, comparisons, reference updates and
`apply`. The compiler supports Microsoft `__assume` in these declarations.
Runtime code discards the operand's side effects. A constant evaluation
checks it. The [intrinsic header client](../tests/abi/msvc_intrin.cpp)
also uses the installed `<intrin.h>` and `<immintrin.h>`. It checks sizes
and alignments from 64 through 512 bits, calls functions returning vectors
and exercises CPU feature and timestamp queries. Both compilers ran all six
edition and optimization combinations successfully.

For `std::make_index_sequence<8192>`, the median of three C++20 syntax-only
trials with the same recursive header went from 25.494 s to 0.868 s after
publishing a complete pack at once. With the new sequence builtin the
corresponding medians were 10.037 s and 0.217 s. Median peak job commit
with the revised binder was 76.9 MiB for the recursive form and 22.7 MiB
for the builtin. These local trials ran alongside other builds. The
[large sequence case](../tests/conformance/cases/library/intseq-generate-large.cpp)
also checks execution and constant evaluation.

The [installed-header tests](../tests/msvc.py) also cover
[limits](../tests/abi/msvc_limits.cpp), [atomic intrinsics](../tests/abi/msvc_interlocked.cpp),
[containers](../tests/abi/msvc_containers.cpp) and
[strings](../tests/abi/msvc_strings.cpp). The container and string clients
use `-lmsvcprt`. They exercise vector construction, ranges, shared and
weak ownership, atomics, string views and character traits. The Microsoft
`initializer_list` layout uses a pair of pointers. The GNU layout uses a
pointer and a count. The [interchange test](../tests/abi/msvc_initializer_list.cpp)
exchanges initializer lists with cl in both directions.

Windows extension mode accepts Microsoft width suffixes, including in
preprocessor expressions, and the C++20 forms of static lambdas and
omitted parameter lists used by these headers. The `novtable` attribute
suppresses the annotated class's own constructor and destructor vptr
writes. The derived class still installs its own vptr. The `__fastfail`
path passes the code in ECX and emits `int 29h`. This path was inspected
in object code without triggering a fail-fast termination.

The [vector operations](../tests/abi/msvc_vector_ops.cpp) include
unaligned loads and stores, splats, comparisons and byte masks on
128- and 256-bit integer vectors. The implementation lowers these
operations to scalar CFIR. Tests also cover 32- and 64-bit forward and
reverse bit scans. Passing these clients does not imply complete SIMD
instruction selection or support for arbitrary Microsoft headers.

The [run-time member check](../tests/conformance/cases/library/member-relation-runtime.cpp)
is a separate comparison. With the installed Microsoft headers cfcpp
returned 42 in C++20, C++23 and C++26 at both optimization levels.
cl returned 1 in all three language modes at both /Od and /O2. cl accepted
the corresponding constant assertion. Keep this discrepancy visible
when comparing the two compilers. Broader use of the Microsoft C++
library remains open.

The [long-name test](../tests/abi/msvc_long_name.cpp) crosses the Microsoft
decoration threshold with functions whose full names occupy 4,095, 4,096
and 4,097 bytes. The first remains literal. The others use `??@` followed
by 32 lowercase hexadecimal MD5 digits and a final `@`. Hashing includes
the full declaration and module suffix. The two compilers exchange both
functions and data in each direction, link order and optimization mode.
Other targets shorten cfcpp's private encodings only above the 65,535-byte
CFIR symbol limit. This does not establish GNU C++ template ABI compatibility.

Both modes expand `@file` before `--`. Use UTF-8 text with an optional
BOM. Ordinary mode accepts single or double quotes, escaped spaces and
nested response files. On Windows it preserves path separators in
`-I"C:\project files\include"` and `objects\main.obj`. Use
`--rsp-quoting=posix` for backslash escapes or `--rsp-quoting=windows`
for Windows double quotes and backslashes in subsequent files, on any
host. CL mode always uses Windows quoting and rejects nesting.
An explicit dependency output covers one input.
`-MMD` omits headers found through system paths and their subtrees.
`-MD` includes them. The files record successful header and embed probes,
imports and physical paths. A newly created file at a previously missing
path can still require a clean rebuild.

### Variable templates across objects

At `75c81d9e` an explicit instantiation definition survives object
generation even when its provider has no local reference. The Microsoft
encoder uses the primary's bound arguments, including packs, to decorate
the variable. Implicit definitions with external linkage coalesce across
objects. An internal-linkage template keeps independent storage.
The declaration and definition checks follow
[`temp.explicit`](https://timsong-cpp.github.io/cppwp/n4950/temp.explicit)
and [`dcl.stc`](https://timsong-cpp.github.io/cppwp/n4950/dcl.stc).

The [mixed client](../tests/abi/msvc_variable_template.cpp) sees only
declarations for the scalar, array and pack instances supplied by the
other object. Both objects also instantiate a writable variable and a
static member. The test compares addresses and observes writes. MSVC
19.52 and cfcpp each supplied the provider in both link orders at
`-O0` and `-O2`. All eight executions returned 42. In a separate C++20
check, all 18 two-unit examples passed in both orders at `-O0` on the
VM and both Windows targets. Only cfcpp compiled those units.

The [edition results](standards.md#variable-templates-and-separate-compilation-on-windows)
count the overlapping configurations once. Self-compiling the seven
changed frontend translation units produced 14 AMD64 objects with the
two Windows targets. This check did not link a new compiler.

### Building a CMake project

For a native C++ project using Ninja, use the [toolchain file](../cmake/cfcpp.cmake)
from a fresh build directory. Pass the full compiler path or put `cfcpp`
on `PATH`. Select the same ABI at compile and link time.

```powershell
$compiler = (Resolve-Path build-win/bin/cfcpp.exe).Path
$toolchain = (Resolve-Path cmake/cfcpp.cmake).Path
cmake -S ../app -B build-win/app -G Ninja --toolchain "$toolchain" "-DCMAKE_CXX_COMPILER=$compiler" "-DCMAKE_CXX_FLAGS=--target=x86_64-windows-msvc"
cmake --build build-win/app --parallel 2
```

The toolchain reads the compiler name and version with `--version --json`.
CMake still checks that it can compile and link and determines the ABI.
The file supplies C++20, C++23 and C++26 flags and Make-style dependency
files. On Windows it uses `lib.exe` or `llvm-lib.exe` for COFF archives
and respects custom archive rules. To compile C with cl and C++ with
cfcpp, add `-DCMAKE_C_COMPILER=cl -DCMAKE_BUILD_TYPE=Release` and
`-DCMAKE_TRY_COMPILE_CONFIGURATION=Release`. Projects that select C++
options by testing the global CMake variable `MSVC` may still choose
flags for their C compiler. Check `CMAKE_CXX_COMPILER_ID` for C++.

The [Ninja test](../tests/driver_cmake.py) links a static library with
spaces in its name and requests response files on Windows. Its
`--mixed` variant also calls a C function from C++. It checks the driver
identity and timestamps after editing the headers of the executable
and library separately. All 12 combinations of project type, edition
and x64 ABI returned 42, 42, 44, 46 and 46, including two no-op builds.
The ordinary driver accepts `/machine:x64` and `/incremental:no` for
Windows x64 links. Neither option selects an ABI. Use `--` before an
input with one of these spellings.

The [named module test](../tests/driver_cmake_modules.py) uses the
[same toolchain](modules.md#named-modules-with-cmake-and-ninja) with
a public C++ module file set. Both x64 ABIs passed under C++20, C++23
and C++26. The checks include paths with spaces, changes in conditional
imports, rebuilding a deleted interface and recovery after a scan error.

Use `-ffunction-sections` and `-fdata-sections` or
[`/Gy`](https://learn.microsoft.com/en-us/cpp/build/reference/gy-enable-function-level-linking?view=msvc-170)
and [`/Gw`](https://learn.microsoft.com/en-us/cpp/build/reference/gw-optimize-global-data?view=msvc-170)
to package COFF functions and data separately. The corresponding disable
flags are `-fno-function-sections`, `-fno-data-sections`, `/Gy-` and
`/Gw-`. The object tests cover strong, local and weak definitions,
rebased fixups and the unwind records associated with each function.
The [cl link tests](../tests/msvc.py) compare the map files with
`/OPT:REF` and `/OPT:NOREF` and check that duplicate strong definitions
produce LNK2005. They also check static and thread-local cleanup with
both link orders.
The driver maps `-Wl,--gc-sections` and `-Wl,--no-gc-sections` to
`/OPT:REF` and `/OPT:NOREF` on Windows. The last request takes effect.
The tests check for an unreferenced byte string in the linked images.
The separate `--gc-ir` option works before object emission.

#### Google Benchmark

The source was `third-party/benchmark` in LLVM revision
`f26360f2150e7ff916f2aa5d5fe3ff32d1780c8c`. A frozen cfcpp at
`56b98276` built the two archives and 30 modern executables for both
x64 ABIs in C++20, C++23 and C++26 at `-O2`. In each of the six builds
65 of 66 CTest entries passed. The one extra target, `cxx03`, requested
C++98 and did not build. Ninja and CTest both returned failure. The cl
reference build passed its 65 registered tests.

The build enabled upstream tests, disabled dependency downloads and
GoogleTest-dependent cases, and used the Windows SDK. The toolchain
mapped the project's C++11 minimum to the selected modern edition and
kept its explicit C++98 request as `-std=c++98`. Neither C++11 nor C++98
is a supported cfcpp dialect. The GNU ABI build passed `kernel32.lib`
explicitly. This exercise covers the tested CMake targets and settings.
It leaves Visual Studio solutions, project-specific compiler dispatch
and dependency scanning for standard C++ modules as separate work.

A separate build used the self-built C++ driver with the MSVC ABI,
the LLVM tree's original CMake sources, the Windows SDK and the host
linker. Both libraries and the modern test executables linked, and
installation completed. CTest passed 65/66 in 87.49 seconds.
The upstream `cxx03_test.cc` explicitly rejects modes from C++11 onward.
The driver rejected `-std=c++98`, Ninja reported a failed build, and
CTest reported the missing executable. The test was retained.

## Querying x86-64 CPU features

The Windows headers expose `__cpuid` and `__cpuidex` through
`<intrin.h>`. The shared declarations use C linkage so the same
translation unit can include the Windows SDK. The GNU-style
`<cpuid.h>` also supplies register-output forms, `__get_cpuid_max`,
`__get_cpuid` and `__get_cpuid_count`. The x86-64 backend runs CPUID
on the target and stores EAX, EBX, ECX and EDX in order. The VM
diagnoses an attempted query. This interface does not establish that
the OS saves extended register state.

The [mixed tests](../tests/abi/msvc_cpuid.cpp) call between cl and
cfcpp at both optimization levels and in both link orders. With
`-include cpuid.h`, cfcpp also compiled LLVM's original
`lib/TargetParser/Host.cpp` without defining a foreign compiler's
identity macros. LLVM retains its own fallback for XGETBV.

The driver also accepts direct calls to the Microsoft declarations of
`__rdtsc` and `__rdtscp`. The [mixed test](../tests/abi/msvc_timestamp.cpp)
passed eight executions. It checks CPU support before using RDTSCP and
guards the 32-bit auxiliary output with adjacent sentinels. In Microsoft
extension mode a matching C declaration can come from the installed
headers. Ordinary overloads and functions defined in the translation
unit still use normal calls.

On x86-64, `__builtin_readcyclecounter`, `__builtin_ia32_rdtsc` and
`__builtin_ia32_rdtscp` lower to [CFIR operations](../src/ir/ir.hpp).
The optimizer keeps discarded reads. The [statement parser](../src/front/stmt.cpp)
also supports a limited GNU asm form with a single `rdtsc` or `rdtscp`,
32- or 64-bit integer outputs in `=a`, `=d` and (for RDTSCP) `=c`,
optional `memory` and `cc` clobbers, an empty barrier, `nop`, `pause`
and the three memory fences. Output places are evaluated once. Other
instructions, inputs and unsupported constraints are diagnosed. This
does not provide a general assembler, MS-style asm blocks or VM emulation.

## Windows validation snapshots

The x64 MSVC Release rebuild at `619c6a26`, including the braced
argument changes, passed all 18 CTest entries with two workers in
859.65 seconds. The module and MSVC entries took 738.80 and 431.82
seconds respectively. The mixed CMake client took 12.41 seconds.

A Release build with MSVC at `4ebfe734` passed 18/18 CTest entries
with two workers in 727.62 seconds. The MSVC checks took 420.58 seconds
and the module checks took 632.49 seconds. Both ran concurrently. The
protocol test used the Python schema dependencies. The run also included
the Windows, incremental, provider and mixed CMake client tests.

Separate cfcpp compilations at `-O2` produced AMD64 COFF for five
changed front-end files per ABI at `4ebfe734`. The braced argument
change at `f5ff1a55` covered three files per ABI. In an independent
test, five module providers emitted declaration-only interfaces. After
removing the provider sources from the search path, each importer
compiled and linked separately for three editions and two optimization
levels. The 30 MSVC links were clean. All 30 GNU links emitted LNK4210
for the custom entry point. A separate execution check verified that
all 60 executables returned 42.

On Debian under WSL, Clang 19.1.7 checked the syntax of 14 changed
source files through `4ebfe734`. An earlier Linux build at `0fc8b02e`
passed 15/15 CTest entries in 340.09 seconds. The later syntax check
does not exercise the backend. These runs leave macOS unverified.

An isolated MSVC Release build of `883ba2d5` completed all 274 Ninja
steps and passed 18/18 CTest entries in 1,578.36 seconds with two test
workers. The MSVC entry took 623.58 seconds and the module entry took
1,068.69 seconds. Their times overlap.

A development driver containing the x64 changes through `13905d1b`
and the earlier frontend passed 97 backend and IR tests, with 13
existing skips. A separate differential run with 256 generated
functions exercised mixed integer and floating-point parameters,
argument reordering, volatile stores and loops. Eight programs returned
42 under cl, then under cfcpp at both optimization levels on the VM
and both Windows x64 ABIs. The 16 Linux objects also returned 42 after
linking with GCC 14 in WSL.

The [dependent-name update](standards.md#enclosing-classes-and-qualified-template-names-on-windows)
passed 285 module tests plus the stacktrace IR regression. The NTFS
hard-link alias test skipped in the sandbox and passed on a direct
host rerun. These targeted runs and the clean CTest build used
different snapshots.

### Overlapping x64 block transfers

The [x64 backend](../src/backend/x64.cpp) now preserves the source bytes
of a block copy with overlapping operands. A reduced IR program returned
42 on the VM and 0 on both Windows targets before `614482f8`. It now
returns 42 on all three. Small copies load the source into registers
before storing. Larger copies choose the traversal direction from the
addresses. The [backend regression](../tests/backend.py) covers 29
lengths, six shifts and two fill values, checking the adjacent bytes
as well as the destination. The Windows backend and IR run passed 99
tests and skipped 13.

An independent comparison with `memmove` and `memset` exercised 266
lengths through 4,097 bytes. All 187,264 comparisons per target passed
on Windows GNU, Windows MSVC and Linux x64 under WSL. The generated
stress object grew from 70,524 to 81,932 bytes on Windows. A separate
comparison of eight compiler sources with the same frontend at C++23
`-O2` on Windows MSVC reduced combined code size from 4,932,388 to
4,890,548 bytes and total object size from 18,719,637 to 18,678,613.
These measurements describe code size only.

### One-shot compilation of LLVM PassBuilder

With the parser changes in `45c05a5c`, [preprocessing](../src/front/pp.cpp)
normalizes an expiring token vector in place. The
[module graph](../src/front/module_scope.cpp) can then transfer a
standalone input to the parser. Header units, module providers and
reusable API calls preserve their inputs. The engine releases semantic
state before optimization. The [pipeline test](../tests/pipeline_module.cpp)
checks both ownership modes and system-header exception specifications.
All 288 Windows module tests and eight embedding and module API CTests
passed with this build.

Successive Release drivers compiled the same LLVM
`lib/Passes/PassBuilder.cpp` with the same CMake response file.
The preprocessed input contained 1,401,593 tokens. All drivers
produced the same 29,787,314-byte AMD64 COFF object with SHA-256
`0a49340e71ac48ad28c6d59697d23b1317a276e9be7b161e125736248c6b43c1`.

| Parser input | Peak job MiB | CPU seconds | Elapsed seconds |
| --- | ---: | ---: | ---: |
| Copied | 4,815.45 | 895.55 | 1,019.66 |
| Transferred | 4,503.13 | 886.11 | 1,026.97 |
| Transferred, shared source paths (`73b1890a`) | 3,415.55 | 856.13 | 986.50 |
| With variable templates and functional conversions | 3,415.36 | 883.36 | 1,008.33 |
| With lazily allocated scope tables | 2,445.53 | 815.28 | 971.19 |
| With direct constant evaluation dependencies | 2,440.87 | 225.23 | 249.88 |
| Same driver, second run | 2,440.06 | 225.92 | 266.16 |

A [source location](engine.md#source-locations-and-cancellation) now shares the file name. On this MSVC
build, `Loc` shrank from 48 to 32 bytes, `Token` from 112 to 96 and
`Node` from 168 to 152. This saves storage in the preprocessed input,
delayed bodies, template declarations and retained syntax tree.
The shared paths reduced the measured peak by 1,088 MiB after input
transfer. Allocating the scope tables on the first binding saved another
970 MiB on this input. These are individual measurements on a loaded host.
Elapsed time varied independently of CPU time.
The earlier, separately limited LLVM build used another driver. This
comparison leaves its original resource failure in the build log.

### Reducing constant evaluation work

The [evaluator](../src/front/constant.cpp) can build a small VM program
when all direct callees have bodies and the generated instructions
need no static data. It follows recursive calls once per definition and
checks the emitted instructions for additional dependencies. A global
address, indirect call, unresolved definition or active reflection
uses the translation unit's ordinary linkage environment. The
[protocol trace](protocol.md) records this choice in `vm_dependencies`.

The same two frontend sources were compiled at `-O2` for the MSVC
target throughout. Both object files retained their SHA-256 digests.

| Source | Before scope tables, MiB / CPU s | Lazy tables, MiB / CPU s | Direct dependencies, MiB / CPU s |
| --- | ---: | ---: | ---: |
| `template.cpp` | 948.39 / 55.00 | 667.82 / 50.83 | 666.45 / 21.98 |
| `decl.cpp` | 1,025.21 / 52.61 | 704.28 / 47.23 | 704.29 / 21.69 |

The lookup tests passed 256/256 checks on each of the VM, Windows GNU
and Windows MSVC profiles. The constant evaluation checks covered
491 files and passed 1,886/1,886 on each profile. The 840 CLI/C
comparisons also passed with JSON Schema validation enabled.
These measurements do not predict the build time of all LLVM targets.

### Preserving registers across x64 calls

The [x64 encoder](../src/backend/x64.cpp) saves any RBX and R12 through
R15 homes it uses, accounts for the pushes in frame alignment and
restores them on each return. The [COFF writer](../src/backend/coff.cpp)
describes each completed push with `UWOP_PUSH_NONVOL` at the instruction's
end offset. The [unwind test](../tests/abi/unwind.cpp) calls
`RtlVirtualUnwind` with five saved registers and checks the caller's
register values and stack pointer, including partial prologue and
epilogue states. Eight stack walks and 16 MSVC exception transits
through passive cfcpp frames passed. Handling a foreign exception in
a cfcpp catch block needs separate verification.

At `ce890c73` the Windows backend and IR run passed 102 tests with 13
skips. A separate differential run compared returned values and memory
effects against 60,001 deterministic inputs at each of `-O0` and `-O2`
on each Windows x64 target and Linux x64 under WSL. The
[code size measurements](status.md#native-calls-and-x64-registers)
use fixed CFIR inputs.

## Bootstrap audit

In an x64 Developer PowerShell, use the host SDK and linker without a
sysroot. Run one profile at a time. The [audit](audit.md#rebuild-the-compiler)
stores intermediate objects beside the report. Add
`--filter '^src/tools/'` for a translation-only subset with object checks.

```powershell
python tests/conformance/upstream.py --suite bootstrap --bin build-win/bin --bootstrap-target x86_64-windows-msvc --memory-mib 2048 --timeout 180 --progress 1 --json build-win/bootstrap-msvc.json
python tests/conformance/upstream.py --suite bootstrap --bin build-win/bin --bootstrap-target x86_64-windows-gnu --memory-mib 2048 --timeout 180 --progress 1 --json build-win/bootstrap-windows.json
```

The compiler builds add [narrow host declarations](../lib/runtime/windows/bootstrap)
for process creation, clocks, random bytes and binary streams. The build
links the SDK's `bcrypt.lib`. Ordinary target programs keep their original
include paths. The runner checks AMD64 COFF objects, PE32+ console images,
and both VM and native execution of a small template program by a linked
compiler. A failed translation prevents linking. An object count alone
does not establish self-hosting.

The Windows stage links the same [application manifest](../src/tools/cfcpp.manifest)
and reserves the same 32 MiB stack as the CMake driver. The smoke source
name includes a space and characters outside the local ANSI code page.
For a second stage add `--bootstrap-stages 2 --timeout 720 --memory-mib 3072`
in place of the shorter limits above. Each invocation compiles one
translation unit at a time and compares both objects and executables.

### Building cfcpp with its own CMake toolchain

Start in a clean build directory in an x64 Developer PowerShell.
Use the executable from the MSVC Release build as the C++ compiler.

```powershell
$compiler = (Resolve-Path build-win/bin/cfcpp.exe).Path
$toolchain = (Resolve-Path cmake/cfcpp.cmake).Path
$env:CMAKE_NINJA_FORCE_RESPONSE_FILE = "ON"
cmake -S . -B build-win/self -G Ninja --toolchain "$toolchain" -DCMAKE_C_COMPILER=cl "-DCMAKE_CXX_COMPILER=$compiler" "-DCMAKE_CXX_FLAGS=--target=x86_64-windows-msvc -O2" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release -DCMAKE_CXX_FLAGS_RELEASE=-DNDEBUG -DCFCPP_BUILD_MODULES=ON
cmake --build build-win/self --parallel 2 --target cfcpp wire providers embedding
cmake --build build-win/self --parallel 1
ctest --test-dir build-win/self --output-on-failure -j 2
```

The C compiler still builds the wire client. C++ sources get the bootstrap
headers, the generated revision header and the selected target. The driver
link embeds the application manifest and sets a 32 MiB stack reserve.
Ninja uses the host librarian and linker. Building the module interfaces
one at a time limits the peak while reading transitive imports.

The generated revision header follows incremental builds. For a Git
archive, `cmake/archive-revision.txt` records the source commit even
when the build directory has no repository metadata. Compare the
revision in protocol manifests when timing independent compilers.

The MSVC Release build with the changes through `1b068ad9` passed 17/17
CTest entries. A separate development run of the CMake self-build at
`26558381` used `-O0`. Its linked driver passed the three CMake tests
and incremental compilation. Restoring the original test fixtures from
that revision allowed the Windows and protocol checks to pass. The
provider test exceeded its 90 second limit. In a separate timing run
with a longer per-request limit, all 26 rows agreed across disk, memory,
the driver and the C client. The module request and replay took 98 to
105 seconds each on the loaded host. This remains a timing failure
under the original test settings.

For the module source snapshot at `6c4535ca`, successive development
builds of cfcpp compiled the 25 interface units and seven test consumers
to AMD64 objects. The last two consumers needed the
[header lookup fix](modules.md#header-visibility) at `5bfb2003`. This
counts translations across several runs. It does not establish a full
link or a CTest result for a single self-built configuration.

A fresh self-build from `e949bd2b` subsequently built the driver, all 25
interfaces and all seven module consumers together using the CMake
configuration above. A serial CTest run with `-R '_module$'` in that
build passed 7/7 in 249.84 seconds, including
218.31 seconds for `providers_module`. The separate Windows driver
test passed in 1,159.57 seconds. The ordinary `providers` test timed
out waiting for its consumer at 90 seconds. The two provider tests use
different entry points and limits.

Building the same source with inlining and register allocation
(`e9223b88`) gave 7/7 module tests in 187.40 seconds and 8/8 separate
core tests in 1,287.46 seconds. These included the mixed CMake client,
Windows integration (851.31 seconds), protocol and incremental rebuilds.
The ordinary `providers` entry still exceeded the 90-second limit.
In a separate timing experiment the 26 provider responses were identical
for the original, inlined and register-allocated builds. Provider CPU
times were 187.47, 170.14 and 131.94 seconds, respectively.

A later self-build of the same sources completed in 2,044 seconds.
The separate core run passed eight of nine tests. The ordinary
`providers` consumer exceeded 90 seconds again. Run independently,
it produced the same 26 responses in 101.83 seconds of wall time,
including 80.47 seconds of CPU time. The CTest timeout still counts
as a failure.

The following measurements used the same `cfcpp.front` source and
24 prebuilt providers with C++23 and `x86_64-windows-msvc`.
Peak committed memory came from the Windows job containing the driver.

| Image creation | Peak MiB | Interface bytes |
| --- | ---: | ---: |
| Original | 4,337.6 | 86,426,908 |
| Move token rows into reserved arrays | 3,951.3 | 86,426,908 |
| Release the parsing context before encoding the graph | 2,865.6 | 86,426,908 |

All three images had SHA-256
`211c4a5171c009e6575605af2d133a360adf3f4f6aa3d95fc64619acd30376a5`.

### Running CTest with a self-built driver

Two frozen source trees used the Windows MSVC ABI toolchain, Release,
Ninja and a single build worker. Each run first built the driver,
embedding, providers and wire targets. A second build added the C++
module test executables.

| Snapshot | Driver build (s) | Core CTest | Module build (s) | Module CTest |
| --- | ---: | ---: | ---: | ---: |
| `73b1890a` | 3,638 | 9/9 | 1,659 | 7/7 |
| `d1283e20` | 2,099 | 9/9 | 1,478 | 7/7 |

The core checks cover embedding, revision, CMake integration, Windows
execution, providers, protocol and incremental builds. The seven module
checks exercise the C++ API. These selections exclude the full Python
module and MSVC suites. On `d1283e20` they took 927.44 and 67.66 seconds,
respectively.

Both self-built drivers produced the same 26 provider outputs, with
combined SHA-256
`28f9cfb72c2fe073146d34d5f305368b774cba2778bcfb324d602bb7452568df`.
The earlier driver took 52.50 CPU seconds and peaked at 314.86 MiB.
The later one took 48.48 CPU seconds and peaked at 309.47 MiB. The
sources and host load differed between the runs.

### Timing the self-built compiler

Three versions of the compiler built the same `e949bd2b` sources at
`-O2` for `x86_64-windows-msvc`. The first used the original optimizer.
The second added the inliner from `c23bb4a6`. The third also used the
x64 register changes from `e9223b88`. The host row uses a Release
driver compiled by cl. The [encoder comparison](status.md#native-calls-and-x64-registers)
isolates the changes in generated code.

| Driver | Executable bytes | Records CPU seconds | Modules CPU seconds |
| --- | ---: | ---: | ---: |
| MSVC Release | 8,189,440 | 2.04 | 6.38 |
| Original self-build | 62,065,664 | 23.87 | 74.60 |
| With inlining | 61,934,080 | 22.23 | 71.99 |
| With inlining and register allocation | 45,494,784 | 16.53 | 53.06 |

Each cell averages two Windows job CPU measurements in opposite run
orders. Each invocation consumed one `--request` generated by
`scripts/request.py --std c++23 --stdlib` for `examples/records.cpp` or
the four source files in `examples/modules`. For each input, all eight
responses had the same SHA-256. CPU time fell by 30.7% and 28.9% across
the self-builds. These are two workloads on one shared machine. The
optimized driver still used about eight times the host driver's CPU
time and peak memory for the modules case remained around 505 MiB.

A follow-up run used the same source, flags and two run orders. It
included the private-store and x64 changes through `7c733a73`. Each of
the six responses for an input had the same SHA-256.

| Driver | Executable bytes | Records CPU seconds | Modules CPU seconds |
| --- | ---: | ---: | ---: |
| MSVC Release | 8,189,440 | 2.00 | 6.49 |
| Register allocation | 45,494,784 | 16.48 | 51.52 |
| With the later x64 changes | 33,764,864 | 10.80 | 33.41 |

The executable shrank by 25.8% and CPU time fell by 34.5% and 35.2%.
The small sum example also produced identical output. Its CPU times
were under a tenth of a second and showed no consistent benefit. The
modules input still used about 505 MiB. A separate run of the 26
provider requests preserved the output hash and used 85.25 CPU seconds,
down from 131.94. Elapsed time was 122.13 seconds under load. That
measurement exceeded the regular test's 90-second limit.

The same self-build passed all seven module consumer tests in 132.80
seconds. The remaining selection passed eight of nine tests, including
the Windows driver in 532.26 seconds. The ordinary provider test still
exceeded its 90-second limit. Three large module compilations exhausted
the 4,900 MiB job limit with two workers. A single-worker retry with
the same limit completed the build.

Another pair of self-builds used the same `e949bd2b` sources with
C++23, the MSVC target and `-O2`. The later build included the
forward-branch inliner. The standalone provider runs returned identical
bytes for all 26 requests.

| Driver | Driver bytes | Provider CPU seconds | Elapsed seconds | Peak MiB |
| --- | ---: | ---: | ---: | ---: |
| Prior build | 32,713,216 | 80.47 | 101.83 | 464.95 |
| With branch inlining | 32,376,832 | 61.58 | 98.74 | 464.38 |

The later build again passed eight of nine core CTests. Its Windows
driver, protocol and incremental build checks passed. The provider
executable exceeded the original 90-second limit. The standalone
measurements include extra time for completion and preserve that
CTest failure.

### Three successive Windows builds

At `1afa9c7e` the C++23 bootstrap built all 160 translation units
at each stage, linked the result, and ran a VM and a native client.
All six clients in each execution mode returned 42. The table compares
the SHA-256 of every object at stages two and three with the corresponding
object at stage one. Each row also has a single executable hash across
all three stages.

| Target | Second build | Third build | Executable SHA-256 |
| --- | ---: | ---: | --- |
| `x86_64-windows-gnu` | 160/160 | 160/160 | `ebc1a714a85cb7daf9e1766fe95071141abbdfb5aa735374b46b7a005e5917e9` |
| `x86_64-windows-msvc` | 160/160 | 160/160 | `c3bee582671e822daa8fa2b56b89a66800ce11862803aa221f727168d5e02eab` |

The snapshot predates the explicit GNU target name. Its reports use
the old spelling. To repeat the procedure on a newer checkout use the
commands above with `--bootstrap-stages 3 --timeout 3300 --memory-mib 3072`.
Keep the same source tree, headers and SDK through all stages. The
result measures reproducibility on this host. It still uses the host
linker and the Windows bootstrap declarations.

A second frozen C++23 bootstrap at `a9d02c9f` used 166 translation
units, a 3,600-second timeout and a 3,072 MiB memory limit. The initial
driver had SHA-256 prefix `36e499b48408`. Every translation passed,
each stage linked, and both the VM and native smoke client returned
42 at every stage. The counts compare each later stage to the first.
The executable hash is identical across the three builds of each ABI.

| Target | Second build | Third build | Executable SHA-256 |
| --- | ---: | ---: | --- |
| `x86_64-windows-gnu` | 166/166 | 166/166 | `abca2ae94d55e1630eff9b84dc6525e0aa1c1dd378124435235984957c9903f5` |
| `x86_64-windows-msvc` | 166/166 | 166/166 | `57ce62a72fadddb3fd8c20b40feecdf3882d863a2f7f9945ce3956588169baa9` |

### Rebuilding and running module tests

At `4e9cae44` and `2a2fcba5`, MSVC Release builds passed all 14 CTest
entries. These runs included the module suite and native mixed-object
and DLL executions. The [class DLL test](../tests/abi/dll_class.cpp)
at `b39cb351` also takes the addresses of both implicit assignments in
the client. The provider calls its own copy assignment. All eight
executions passed. At both optimization levels, `dumpbin /imports`
confirmed that the Microsoft ABI client imported the two decorated
operators from the MSVC DLL. A client with weak local definitions could
otherwise give the same result.

Both x64 profiles at `231fccb7` completed two consecutive builds. Each
stage ran a VM and a native program returning 42. The second stage
reproduced every object and the first-stage executable.

| Target | Identical objects | Executable SHA-256 |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 160/160 | `b59c99b261e191caab5d16dea88cffb3227b04f2c0f304aac324ce1badc7fa6b` |
| `x86_64-windows-msvc` | 160/160 | `e8d253942e0434346179074fafb72941b1918455e5d10deacdb4af0b7ce99129` |

The MSVC Release builds at `231fccb7`, `362dca8a` and `d15fd097` each
passed all 14 CTest entries, including 253 module tests. At `d15fd097`
the compiler also emitted Microsoft x64 objects for all six changed
frontend sources. This targeted check omitted the link step.
At `171b09aa`, all 14 entries passed with 254 module tests. The two
changed frontend translation units also produced Microsoft x64 COFF
objects in a filtered bootstrap. A 94-interface comparison covered
static member bindings, imported generic lambdas and chained defaults
in C++20, C++23 and C++26. After removing the provider sources,
each of the three targets passed 396 executions and 84 diagnostics.
These counts overlap the [constraint tests](standards.md#class-template-constraints-and-aliases-on-windows).

At `84963844`, the Release build passed 14/14 CTest entries, including
263 module tests. A filtered bootstrap compiled 19 translation units
to Microsoft x64 objects. This smaller check did not link a stage.
The [independent module tests](modules.md#declaration-only-interfaces)
also exercised declaration order and unevaluated parameter uses.

At `e7a5d736` the Release build passed all 14 CTest entries. The
[friend function template tests](standards.md#friend-templates-and-c-callbacks-on-windows)
used the same compiler in both Windows modes and on the VM.

Both x64 profiles completed two stages at `c1209920`, with a 3,072 MiB
limit per process and a 3,000 second timeout. Both generations returned
42 on the VM and native smoke programs. A separate comparison read back
the object files and executables.

| Target | Identical object pairs | SHA-256 of both generations of cfcpp.exe |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 160/160 | `5ebd3eb8e299855154d9e09ac22e217adcbd6f088c7deb7db9452dedf814925e` |
| `x86_64-windows-msvc` | 160/160 | `e3393238df4e27a183f9a85682bc8ecde9ed5b466df31c4e83ef2a08242edb7d` |

At `656f6419`, all 14 CTest entries passed. The host module suite ran
255 tests, including the file link test that could not run in the
restricted environment. In both ordinary and semantic-only compilation,
six invalid exported class templates were diagnosed at the offending
line in the provider. The [targeted conformance runs](standards.md#class-template-constraints-and-aliases-on-windows)
used the same MSVC Release compiler. A filtered bootstrap compiled the
five changed frontend sources to Microsoft x64 objects without linking.

A wider VM run before `bf87f0ac` passed 19,995 of 20,001 checks.
All six failures came from [nested slice views](../tests/conformance/cases/library/view-slice-nested.cpp).
The constrained primary and its friend declaration had different
template heads. The [iterator headers](../lib/c++/include/__cf/counted_iterator)
now repeat the constraints on the friend, including the order of the
requirements on [common_iterator](../lib/c++/include/__cf/common_iterator).
All 1,284 focused checks across 86 files passed after the fix on the VM
and both Windows targets. This rerun includes the six failing configurations.

An independent compilation check at `f2aec5f0` used 140 class template
interfaces. The provider source was removed before compiling the
consumer. Each target passed 672 executions and 84 diagnostic checks
using semantic images and separate VM IR or Windows COFF files.

The [snapshot runner](../tests/conformance/runner/snapshot.py) now
uses up to four Windows file workers before compiler jobs begin.
On one loaded x64 machine with the same Release tools and 15,466 cases,
snapshot creation took 85.6 seconds, down from 473.3 seconds.
This excludes parsing the test plan, running jobs and deleting the
temporary tree. All recorded input digests were identical. Independent
verification after setup took 13.4 seconds with the new runner and
20.7 seconds with the previous version. These are single samples.
The runner tests include [copy and read errors, changed sources and changed
sibling files](../tests/conformance/test_runner.py).

Two additional comparisons at `231fccb7` exercised independent
compilation with both Windows targets and the VM. Providers emitted
semantic images without source tokens and separate COFF objects or VM
CFIR. Consumers compiled after removal of the provider sources. Positive
cases then linked and ran at O0 and O2. Diagnostics were checked once
per target and language mode.

| Provider and consumer selection | Executions | Diagnostic checks |
| --- | ---: | ---: |
| 41 interfaces for constrained special members, C++20/23/26 | 558/558 | 90/90 |
| 18 interfaces for [immediate signatures](../tests/conformance/cases/modules/semantic-reflection-signature-member-template.cpp), C++26 | 72/72 | 18/18 |

Four further negative cases in the module suite checked the provider
filename and declaration text when a reflected type appeared in a
declaration that required an immediate function.

Both x64 profiles at `41a2418a` completed two 160-unit builds with
`--bootstrap-stages 2 --timeout 2700 --memory-mib 3072`. For each profile
the two generated executables matched and both returned 42 in VM and
native smoke runs. A separate SHA-256 comparison of the files on disk
confirmed all object pairs and executables.

| Target | Identical object pairs | SHA-256 of both generations of cfcpp.exe |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 160/160 | `01ed6cb285825d17d3cf2003ead4d74d0f3e8d9ebf5d6e9000b458ef2b1f8c1e` |
| `x86_64-windows-msvc` | 160/160 | `2e4905a6d818f2b2de49d295c8e30ecb0bfacf371495e58279c5442a5500a63d` |

At `972dd54a`, the MSVC-built driver compiled all 160 C++23 translation
units for each Windows x64 profile. Each resulting first-generation
compiler passed all 2,388 observations on its matching native target
from 470 module and diagnostic sources. These included 2,158 executions at O0 and
O2, 221 translation checks and 9 verification checks. The two-stage builds used a
3,072 MiB limit per compilation and a 2,700 second timeout. Both
generations returned 42 in the VM and native checks. An independent
SHA-256 comparison matched every object pair and both compiler binaries
on each profile.

| Target | Identical object pairs | SHA-256 of both generations of cfcpp.exe |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 160/160 | `e4d5025da4388a071b5957ffd3c214133dc01ff5c4c8a2c30c03b3b49b73f049` |
| `x86_64-windows-msvc` | 160/160 | `9eb3ca0c1f4dee80fbf0e1922c9d6c33d1e32589e0aeadc4c8ed275c786f18a4` |

At `a1fffe93`, both profiles completed two 159-unit builds with
`--bootstrap-stages 2 --timeout 2700 --memory-mib 3072`. Each generation
returned 42 from the VM and native smoke programs. Independent SHA-256
checks matched all object pairs and both copies of the compiler for
each profile.

| Target | Identical object pairs | SHA-256 of both generations of cfcpp.exe |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 159/159 | `e1af34590b66d905b39f092612d59b0d2d2c9da86077b4ce8c42701b6c26f0a9` |
| `x86_64-windows-msvc` | 159/159 | `5fe765fd00e5146451526f2fbb8e9c9bf94ee5820da790b275dacb366e9c2dad` |

At `549138d7`, both profiles compiled all 159 translation units in each
of two stages with `--bootstrap-stages 2 --timeout 1800 --memory-mib 3072`.
Each compiler passed both the VM and native smoke programs.

| Target | Identical object pairs | SHA-256 of both generations of cfcpp.exe |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 159/159 | `9bddbab3e2a3d811172ac4ca56d603009508c8d4c5bc8848b5f40e959c1a4e87` |
| `x86_64-windows-msvc` | 159/159 | `77179f93cc8dd936ec40a6eedd1a042e4f71a6692f9613592facdcbe5c89d825` |

### Two-stage x64 builds at `d6581134`

Both targets compiled all 159 C++23 sources twice using
`--bootstrap-stages 2 --timeout 1800 --memory-mib 3072`. Each compiler
ran the Unicode-path example through both the VM and native execution.
All eight executions returned 42. A separate pass recomputed SHA-256
over each object and compiler in both build directories.

| Target | Identical object pairs | SHA-256 of both generations of cfcpp.exe |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 159/159 | `e80a3d63f32e28be3f731dd2b53483a94353b1ca40807e543f588a771bbe10b1` |
| `x86_64-windows-msvc` | 159/159 | `88acc3e35aed073f25dc4dace78cfb590e5bb38da9b06183104bcdf2dc7359d2` |

The hashes cover one checkout and its toolchain. The two profiles use
different layouts, so each comparison pairs the same target across
generations. These tests still use the host linker and Windows SDK.

### Reproducible x64 build at `67aefba3`

Each target built all 158 C++23 translation units with the MSVC-hosted
compiler and rebuilt them with the resulting compiler. Both runs used
`--bootstrap-stages 2 --timeout 1500 --memory-mib 3072`. The limit
applies separately to each compiler process. Both generations ran the
Unicode-path example through the VM and as a Windows executable and
returned 42 in each mode.

| Target | Byte-identical objects | SHA-256 of both compiler executables |
| --- | ---: | --- |
| `x86_64-windows-gnu` | 158/158 | `12c5f329af977787738d1ec46fdec736078b7bd0311eb168f02fc92282a988e0` |
| `x86_64-windows-msvc` | 158/158 | `910069d404eab92be9e8f0e9c7f3bf1b9b53bcb0e598b94e769b350bb695b0ca` |

At `002fb33d`, the ordinary Windows target matched 154 of 158 objects.
The four differences came from the order in which the host evaluated
operands while building the member call. The [sequencing fix](https://github.com/ecnelises/cfcpp/commit/04bfc275)
made the generated instructions reproducible here.

The first-generation MSVC-profile compiler also passed 29,079 VM
observations from 6,648 non-library sources in the same snapshot
(`--filter '^(?!library/)'`, levels 0 and 2). The same compiler passed
5,212 C++26 library observations in a separate VM run at O2. Of these,
4,849 ran programs, 344 verified IR and 19 checked translation. This
leaves other library editions and optimization levels unmeasured by
that compiler. These builds still rely on the Windows SDK and host
linker.

A later Windows MSVC ABI build of `4ccd4960` compiled all 166 translation
units of the bootstrap, linked the first-stage executable and ran both
the C++23 VM and native smoke programs. Both returned 42. The executable
SHA-256 was `53a425b623a4d714e37a17f6c6d1d8d318daa65c90f66f1819287864a2a0e7a5`.
This check stopped at the first stage.

For Windows executables, `--stack-reserve=bytes` passes a positive decimal
size to [LINK /STACK](https://learn.microsoft.com/en-us/cpp/build/reference/stack-stack-allocations).
`--windows-manifest=path` embeds an application manifest using
[/MANIFESTINPUT](https://learn.microsoft.com/en-us/cpp/build/reference/manifestinput-specify-manifest-input).
Use the compiler manifest to request UTF-8 narrow arguments on systems
supporting [activeCodePage](https://learn.microsoft.com/en-us/windows/apps/design/globalizing/use-utf8-code-page).
Both options are explicit. Ordinary programs keep the linker's stack and
code page defaults. The [driver test](../tests/windows.py) reads the
PE32+ stack reserve, round-trips a Unicode argument and rejects a
manifest that aliases the output.

## Building LLVMDemangle

A configured LLVM tree provides `include/llvm/Config/llvm-config.h`.
Use Python 3.11 or later and an x64 Developer PowerShell with `cl`,
`lib` and `link` on PATH. Pass the checkout root that contains both
`llvm` and `libcxxabi`. The [test](../tests/llvm_demangle.py) builds
the component and a separate [client](../tests/llvm-demangle.cpp)
in temporary directories. No LLVM object or library is reused.

```powershell
python -B tests/llvm_demangle.py --bin build-win/bin --source ../llvm/llvm-project --build ../llvm/build --standards 20 23 26 --json build-win/llvm-demangle.json
```

With cfcpp `437540da` and LLVM `f26360f2150e`, all six unmodified
translation units compiled in each of twelve configurations. Both x64
targets built an archive, linked the client and ran it for C++20,
C++23 and C++26 at both optimization levels (0 and 2). The reference
build used MSVC 19.52 in C++20 mode with `/Od /MD /GR-`. Each build
performed the following checks.

| API | Inputs | Distinct inputs | Comparison |
| --- | ---: | ---: | --- |
| `demangle` | 1,450 | 1,428 | Text against the MSVC build |
| `microsoftDemangle` | 1,296 | 1,274 | Text, consumed length and status against MSVC with `MSDF_NoCallingConvention` |
| `itaniumDemangle` | 29,917 | 29,416 | Text against the active libc++abi table |
| `ItaniumPartialDemangler` | 29,917 | 29,416 | Parsing, size including the terminator and the same expected text |

All 750,960 cfcpp observations matched. The first two rows use names
from `llvm/test/Demangle/*.test` including invalid names. The last two
share the [initializer table](../tests/llvm-cases.cpp) compiled by
MSVC. Counts overlap across APIs and builds. The six
`x86_64-windows-gnu` links reported LNK4210 with the [custom
startup](#linking). The six Microsoft ABI links did not. This test
does not exercise all LLVM command-line options, run lit or build a
complete toolchain.

## Building LLVM Support

Use the same configured source and build directories. For a component
build that runs without the rest of LLVM, use [llvm_support.py](../tests/llvm_support.py).
It compiles `ABIBreak.cpp`, `CRC.cpp`, `ConvertUTF.cpp` and `xxhash.cpp`,
archives the objects, then compiles and links a [client](../tests/llvm-support.cpp)
in a fresh directory for each configuration. Both tests use a single
compiler at a time and limit each invocation to 2,560 MiB and 180 seconds.

```powershell
python -B tests/llvm_support.py --bin build-win/bin --source ../llvm/llvm-project --build ../llvm/build --standards 20 23 26 --json build-win/llvm-support.json
```

At `b2890ee2` with LLVM `f26360f2150e`, all twelve cfcpp configurations
built and ran the client. The MSVC reference used C++20 with `/Od`.

| Input | Checks per build | What the client checks |
| --- | ---: | --- |
| All Unicode scalar values | 1,112,064 | Shortest UTF-8 bytes, UTF-16 code units and both round trips to UTF-32 |
| Eight UTF-8 samples | 240 | Status, input consumed, output length and UTF-32 values for five input lengths and six output capacities |
| Byte sequences of lengths 0 through 4,096 | 4,097 | Split updates to JamCRC and outputs of xxHash64 and both xxHash3 widths, including unaligned inputs |

All 13,396,812 observations passed. The text check derives each encoding
from the scalar value. The other two checks compare output lines against
the reference. Each input runs in multiple builds. These numbers measure
that client only. The six GNU ABI links reported LNK4210 here as well.

### Checking all project sources

For a CMake Visual Studio x64 build, [llvm_objects.py](../tests/llvm_objects.py)
reads the source paths, common definitions and includes from the two
Release project files. It compiles each source independently and exits
with failure if any unit fails, retaining the individual results in
JSON. The optional `--objects` directory must be new. This test does
not run MSBuild or use its per-file optimization and code generation
options. It uses C++20 and level 0 by default. The reference compiler
treats `.c` sources as C. The cfcpp probe uses C++ by default and
offers an explicit `--c-compiler cl` option for the MSVC ABI.

```powershell
python -B tests/llvm_objects.py --source ../llvm/llvm-project --build ../llvm/build --target cl --json build-win/llvm-cl.json
python -B tests/llvm_objects.py --source ../llvm/llvm-project --build ../llvm/build --bin build-win/bin --target x86_64-windows-msvc --json build-win/llvm-objects.json
```

| Compiler | Demangle C++ | Support C++ | Support .c |
| --- | ---: | ---: | ---: |
| cfcpp `84963844` | 4/6 | 24/165 | 0/5 |
| cfcpp `b2890ee2` | 6/6 | 116/165 | 2/5 |
| cfcpp `ffaa91bc` | 6/6 | 123/165 | 3/5 |
| cfcpp `73f23b07` | 6/6 | 132/165 | 3/5 |
| cfcpp `46e4457a` | 6/6 | 138/165 | 3/5 |
| cfcpp with SDK headers | 6/6 | 152/165 | 3/5 |
| MSVC 19.52 | 6/6 | 165/165 | 5/5 |

The runs from `b2890ee2` used identical source, configuration and project file
hashes. Rereading the successful objects confirmed x64 COFF machine
identifiers and matching file digests. The 52 remaining failures at
`b2890ee2` included unavailable platform headers, premature uses of an
incomplete JSON key type and access to YAML iterator state. Although
`APInt.cpp` compiled, a separate link experiment still needed additional
stream, error reporting and debug definitions. Subsequent
[complete archive builds](#complete-support-and-demangle-archives)
and [tool runs](#assembling-and-inspecting-llvm-outputs) cover those steps.

At `ccbd5313`, a focused rebuild of `YAMLParser.cpp`, `YAMLTraits.cpp`
and `Statistic.cpp` produced x64 objects. The qualified iterator friends
in `llvm/Support/YAMLParser.h` now grant access to the corresponding
function templates. Another consumer, `AMDGPUMetadata.cpp`, still failed
to find `IO` in the YAML traits header. These probes are separate from
the complete project counts above.

At `ffaa91bc`, eight additional units compiled with no losses from
`b2890ee2`. These include `AMDGPUMetadata.cpp`, `VirtualFileSystem.cpp`,
`FileOutputBuffer.cpp` and `MemoryBuffer.cpp`. The new tag binding
makes `IO` visible to later templates. The fifth regex source to try,
`regfree.c`, also compiled as C++. Both remaining C sources use implicit
conversions from `void *` that C++ does not provide.

At `ffaa91bc` the 42 remaining C++ failures included 15 missing `windows.h` and one
missing `objbase.h`. Three additional trials with the installed SDK
and MSVC include paths encountered a reserved keyword in a macro
directive in `vcruntime.h`. Eight other units needed a still incomplete
`llvm::json::ObjectKey`, and five failed on a base class using-declaration.
The object tests do not establish that the full library links.

At `73f23b07`, nine more C++ files compiled, including `JSON.cpp`,
`Mustache.cpp`, `TimeProfiler.cpp` and `IntervalMap.cpp`. At
`46e4457a`, six more compiled without losing any earlier success.
The compiler now accepts `PointerUnion`'s imported assignments,
the out-of-line member templates used by `BalancedPartitioning.cpp`
and `SourceMgr.cpp`, and repeated base paths in
`VirtualOutputBackends.cpp`. Of 176 files, 147 produced verified
AMD64 COFF objects. The 29 remaining failures include 15 files that
need `windows.h` and one that needs `objbase.h` in this configuration.
Supplying SDK search paths separately reached additional declarations
in those headers.

The SDK-enabled profile is opt-in. In Developer PowerShell add
`--windows-sdk` to the cfcpp object command. The harness adds the
installed header paths after the target library, enables Windows
extensions, defines `NOMINMAX` and selects LLVM's `unistd.h` path.
It leaves compiler identity macros alone. See the
[profile flags](../tests/llvm_objects.py) for the additional architecture
and wide character macros on the GNU ABI.

A run with compiler SHA-256 prefix `9027d6916bfa` produced 161 verified
objects with this profile. Files newly covered include `Process.cpp`,
`Threading.cpp`, `COM.cpp` and `LockFileManager.cpp`. Thirteen C++
files and two C files still failed. The latter were translated as C++.
This run includes a change of SDK configuration relative to the
147-object result.

With the same SDK profile, `7da9651e` produced 164 of 176 objects.
The additional files were `Path.cpp`, `Signals.cpp` and `Optional.cpp`.
All six Demangle files and 155 of 165 C++ Support files compiled.
Three of the five C sources compiled in C++ mode. The cl reference
compiled all 176 files, using C mode for the C sources.

Four clients using UTF conversion, UTF repair, JSON and APInt compiled.
All four links still required missing definitions from other units,
including `raw_ostream` and LLVM error handling. The same clients linked
and ran against the MSVC object set. The independent four-unit Support
archive above exercises a smaller set of dependencies.

## Complete Support and Demangle archives

At `a9d02c9f` the MSVC-built cfcpp driver (SHA-256 prefix
`36e499b48408`) compiled all 171 original C++ units of LLVM
`f26360f2150e` for `x86_64-windows-msvc` using C++20 and `-O0`.
The two project files list 6 Demangle and 165 Support C++ units.
The five Support C units were compiled separately with `cl /TC`.
The independent reference used cl for all 176 units. The Release
project lists supply the sources and common preprocessor settings.
The test uses the active x64 Developer PowerShell, linker, librarian,
Windows SDK and CRT. It does not build all of LLVM via MSBuild.

```powershell
$tree = @('--source','../llvm/llvm-project','--build','../llvm/build')
python -B tests/llvm_objects.py @tree --target cl --objects build-win/host-obj --json build-win/host-obj.json
python -B tests/llvm_objects.py @tree --bin build-win/bin --target x86_64-windows-msvc --windows-sdk --gnu-atomics --c-compiler cl --objects build-win/cf-obj --json build-win/cf-obj.json
python -B tests/llvm_archive.py @tree --bin build-win/bin --objects build-win/cf-obj --report build-win/cf-obj.json --reference-objects build-win/host-obj --reference-report build-win/host-obj.json --output build-win/llvm-tools --json build-win/llvm-tools.json
```

Use new object and output directories. The explicit `--gnu-atomics`
profile defines `GNU_ATOMICS=1` for LLVM's existing fence and CAS
implementation. The driver leaves `__GNUC__` and `_MSC_VER` undefined.
Without this setting the upstream platform guard in `Atomic.cpp`
still rejects the configuration. The default C++ treatment of C files
also rejects the implicit void pointer conversions in `regcomp.c` and
`regexec.c`.

[llvm_archive.py](../tests/llvm_archive.py) checks compiler and project
identities, source and object hashes, COFF machine type, language and
arguments for every unit before building separate `LLVMDemangle.lib`
and `LLVMSupport.lib` pairs. The executables use ordinary object linking.
No `--gc-ir` or replacement C++ objects are used. Four clients matched
the complete reference output byte for byte.

| Client | Output rows | Bytes |
| --- | ---: | ---: |
| APInt, StringRef, UTF | 70,658 | 784,537 |
| Containers | 2,561 | 36,934 |
| JSON | 592 | 24,466 |
| [Stack, CAS, regex and APFloat](../tests/llvm-archive.cpp) | 256 | 8,742 |
| Total | 74,067 | 854,679 |

The unmodified `llvm-undname` tool matched cl in 16 invocations.
These include 1,296 Microsoft symbol lines in seven modes, invalid
symbols, help, version, stdin and raw-file checks. Each comparison
includes the exit status, stdout and stderr. Archiving every object
does not imply that the linker extracted every member or executed every
code path. The GNU ABI, additional editions and other LLVM components
require separate checks.

The same archive command also builds LLVMFileCheck and the original
`FileCheck` executable. On the same revision, all 32 `llvm-undname`
pipelines in 26 upstream Demangle tests passed with each toolchain.
The harness recognizes the supported input redirects, option flags,
check prefixes and expected failure status. It sends both streams to
the same file for `2>&1`, preserving the order of diagnostics. An unknown
pipeline fails the test. A deliberately incorrect input had to trigger
a FileCheck diagnostic on both sides. This covers the Microsoft name
tests, a subset of LLVM's lit suite.

## Checking generated LLVM headers

Using the same LLVM tree and project configuration as the archive
test, the build with the driver changes in `e50965df` repeated the
176-object check and the client, llvm-undname and FileCheck comparisons.
Both toolchains then compiled LLVMTableGen and the registration and
entry point objects of `llvm-min-tblgen`. All 32 generated headers
matched byte for byte. These included the 1,249,079-byte
`IR/RuntimeLibcalls.inc`, where sorting records with equivalent keys
had previously produced a different order.

[llvm_tablegen.py](../tests/llvm_tablegen.py) reuses those two object
directories and reports. Run it with the same compiler, headers and SDK.
It builds independent generators and uses each toolchain's own generated
headers in the next step. The configured Release x64 commands supply
input paths and generator flags. Outputs stay in a new working directory.

```powershell
python -B tests/llvm_tablegen.py @tree --bin build-win/bin --objects build-win/cf-obj --report build-win/cf-obj.json --reference-objects build-win/host-obj --reference-report build-win/host-obj.json --all-tools --output build-win/tblgen --json build-win/tblgen.json
```

`--minimal` stops after header generation. The default full run adds
the option table for `llvm-cxxfilt` and builds that client. `--all-tools`
includes the other configured tool and driver option tables.
`--backend X86` adds the target's generators and can be repeated for
other targets. `--timeout` is in seconds per process. Large target
descriptions can exceed the default 1,200 seconds. A timeout or a
byte difference fails the comparison.

On LLVM `f26360f2`, each toolchain compiled another 115 translation
units for this run. The cfcpp side supplied `-include cpuid.h` for
TargetParser because the source conditionally includes that header using
compiler identity macros. The cl build used `/Zc:preprocessor` for
the C++ option macro expansion in `llvm-cxxfilt`.

| Program | Generated outputs matched | Command results matched |
| --- | ---: | ---: |
| llvm-min-tblgen | 32/32 | 4/4 |
| llvm-tblgen with all tool options | 32/32 | 4/4 |
| llvm-cxxfilt | — | 15/15 |

The 64 matching files total 9,850,048 bytes. Command checks compare
exit status, stdout and stderr, including deliberate failures.

**Separate target comparison.** The original X86 GlobalISel outputs
still differ. Tracing a copy of `GlobalISelEmitter.cpp` reproduced
each original output, with the same 4,185 input rules and scores and
the same 4,270 sampled priority comparisons on each side. Among
equal-score rules, 4611 compared equivalent to both 22516 and 1701,
but 22516 preceded 1701. That equivalence is not transitive as required
by stable sorting. A separate cl diagnostic using a balanced merge of
indices and the unchanged comparator reproduced all 4,185 cfcpp rule
positions and the 7,126,520 output bytes. The normal test keeps the
upstream source and strict byte comparison. These runs cover selected
tools and generators. A complete LLVM build remains open.

## Configuring LLVM with CMake and Ninja

[llvm_cmake.py](../tests/llvm_cmake.py) configures the unmodified LLVM
source tree in a fresh build directory. It uses the
[cfcpp toolchain](../cmake/cfcpp.cmake) for C++ and cl for C. The second
configuration uses cl for both languages. Run in an x64 Developer
PowerShell with the Windows SDK, CMake and Ninja on the path. Both
builds must use the same checkout.

```powershell
$tree = "../llvm/llvm-project"
$tools = "llvm-min-tblgen", "llvm-tblgen", "llvm-cxxfilt", "llvm-undname"
python -B tests/llvm_cmake.py --source $tree --build build-win/llvm-cf --bin build-win/bin
python -B tests/llvm_cmake.py --source $tree --build build-win/llvm-cl --reference
cmake --build build-win/llvm-cf --parallel 2 --target $tools
cmake --build build-win/llvm-cl --parallel 2 --target $tools
python -B tests/llvm_cmake_check.py --build build-win/llvm-cf --reference build-win/llvm-cl --suite base --json build-win/llvm-base.json
```

The profile targets X86 on Windows x64 with the Microsoft ABI, C++20,
RTTI and exceptions. Both trees use Release with assertions off. The
cfcpp build uses `-O0 -DNDEBUG` by default. The reference uses the
project's cl optimization flags. The profile disables DIA, compression
libraries, the LTO and remarks shared libraries, benchmarks and the LLVM
test suite by default. The [project include](../tests/llvm_project.cmake) separates
cl C flags from C++ flags and supplies `cpuid.h` to `Host.cpp` only.
LLVM's configuration probe detected the atomic builtins. The C++ flags
select the GNU atomic interface and append the installed SDK search
paths after cfcpp's own headers. The project include also compiles and
links small C++ programs with 8-, 16-, 32- and 64-bit atomics. LLVM's
CheckAtomic module does not recognize the cfcpp driver on this path.
An unset 64-bit result made ORC request `atomic.lib`, which failed at
link time. The [configuration script](../tests/llvm_cmake.py) checks
both probe results. The mixed CMake test also runs a counter above 2³².

On LLVM `f26360f2` with driver SHA-256 prefix `d725eea7acc5`, all 39 command comparisons
matched cl. The two TableGen tools accounted for four each, llvm-cxxfilt
for 15 and llvm-undname for 16, including 1,296 names in seven modes.
Each TableGen tool also reproduced 32 generated files. A separate
X86 generator run using a Debug build with assertions off still differed on GlobalISel as described above.
The original C build warned about GNU section flags. The project
include now translates those switches to `/Gy` and `/Gw` for cl.
A fresh configuration with driver `fd4947c034a8` rebuilt the five C objects,
`Atomic.cpp` and `SmallVector.cpp` with this adjustment.

The same CMake build completed 746 further Ninja steps for 15 more
tools. FileCheck matched on 32 directives from 26 files and on a
negative input. The llvm-dis comparison included 115 files, 324
successful reference reads and 21 reference rejections. All outcomes
matched. After 13 llvm-mc invocations, both assemblers generated
identical COFF for the call fixture. All four caller and assembler
combinations returned 42. The object tools matched on 165 commands
and the symbol and disassembly tools matched on 159. The four IR suites
compared 106 profile and IR commands, 734 assembly checks, 508 bitcode
checks and 115 analyzer commands. Both versions of llvm-as rejected
`autoupgrade-invalid-name-mangling.ll` with status 1. The diagnostic
varied on reruns of each executable. This accounts for the one raw
difference in that group.

### Comparing upstream LLVM unit tests

Use `--include-tests` in both configurations to build the upstream
GoogleTest executables. The default tool build leaves these targets off.
Start with two new directories so that CMake initializes cl's C++ flags
with `/utf-8`. Some Support tests use literal UTF-8 and byte escapes in
the same expression.

```powershell
$tree = "../llvm/llvm-project"
$groups = "Demangle", "Bitstream", "FileCheck", "LineEditor", "BinaryFormat", "TargetParser", "CAS", "Option"
$targets = $groups | ForEach-Object { "${_}Tests" }
python -B tests/llvm_cmake.py --source $tree --build build-win/llvm-cf-units --bin build-win/bin --include-tests
python -B tests/llvm_cmake.py --source $tree --build build-win/llvm-cl-units --reference --include-tests
cmake --build build-win/llvm-cf-units --parallel 2 --target $targets
cmake --build build-win/llvm-cl-units --parallel 2 --target $targets
python -B tests/llvm_cmake_check.py --build build-win/llvm-cf-units --reference build-win/llvm-cl-units --unit $groups --json build-win/llvm-units.json
```

`--unit` names a directory under `llvm/unittests` with a matching
`NameTests.exe`. It can be combined with `--suite`. Each executable
runs in a separate build-specific directory with the full GoogleTest
filter. The comparison checks names and outcomes, including skipped and
disabled cases. Empty, repeated, failed or incomplete results fail the
check. Sharded runs cannot serve as a full suite.

With LLVM `f26360f2`, driver `3f32ae1a4337` built these eight executables
from a clean Ninja directory. The two builds agreed on 1,212 passes,
four skips in TargetParser and three disabled tests in BinaryFormat
and Option. This includes 34 CAS tests. These results cover the listed
X86 configuration and test executables only.

### Nested class lookup in LLVM

A larger build of `f26360f2` with driver `d725eea7acc5` exposed
failures in six translation units. [The frontend changes](status.md#nested-friends-and-qualified-template-names)
at `020f266c` address three patterns.

| Source directory | Files | Reduced behavior |
| --- | --- | --- |
| Transforms/Scalar | GVN | Hidden friend of a qualified nested key |
| SandboxIR | Instruction, Tracker | Member class template friends |
| CodeGen | AggressiveAntiDepBreaker, Analysis, AtomicExpandPass | Listener destructor using a later field |

Driver `b7b7dcf2c79e` compiled all six unmodified files to AMD64 COFF
using the original CMake compilation database, C++20, the MSVC ABI
and `-O0`. These checks only establish object generation. The
[configuration script](../tests/llvm_cmake.py) also compiles a header
probe from the actual Ninja working directory. A relocated installation
needs its resources in `lib/cfcpp` under the install prefix. Running the
probe in the compiler checkout could mask missing headers.

An additional development driver compiled
`Transforms/Instrumentation/PGOMemOPSizeOpt.cpp` with the same flags.
The profile header uses [GNU bit operations](https://gcc.gnu.org/onlinedocs/gcc/Bit-Operation-Builtins.html).
The [frontend](../src/front/bit_builtin.hpp) recognizes the `int`,
`long` and `long long` families of `clz`, `ctz`, `popcount`, `parity`,
`ffs` and `clrsb`. Conversion follows the target data model. The
[tests](../tests/programs/bit-builtins.cpp) cover argument evaluation
and the Windows 32-bit `long`. The VM diagnoses zero operands for the
public leading and trailing zero builtins. The library's internal
operations retain the defined zero result needed by `<bit>`.

A subsequent Ninja run for 27 tools reported 20 failed C++ objects.
Successive development drivers recompiled all 20 individually from
unmodified sources at `f26360f2`, using the CMake commands with C++20,
the MSVC ABI and `-O0`. The list overlaps the earlier probes.

| Area | Recompiled source files (without `.cpp`) |
| --- | --- |
| Scalar, SandboxIR and instrumentation | GVN, Instruction, Tracker, PGOMemOPSizeOpt |
| OpenMP | OMP, OMPIRBuilder |
| Vectorization | DependencyGraph, InstrMaps, Legality, BottomUpVec, SandboxVectorizerPassBuilder, Scheduler, SLPVectorizer |
| Linking and interprocedural optimization | IRMover, Attributor, AttributorAttributes, GlobalSplit, MemProfContextDisambiguation, OpenMPOpt, SampleProfileProbe |

The SLPVectorizer compilation took 736 seconds with a peak of about
2,990 MiB and produced a 25,891,140-byte object. The MemProf compilation
took 319 seconds and produced a 17,979,846-byte object. Keep these
individual compilations separate from a clean build, linking the tools
and testing their output.

### Replaying 25 CMake failures

With LLVM `f26360f2150e7ff916f2aa5d5fe3ff32d1780c8c`, the 27-tool
build using the `020f266c` sources (driver SHA-256 prefix `b7b7dcf2c79e`)
stopped at step 1,677 of 2,107 after 22,213 seconds. It had 25 failed
C++ compilations. A replay with `d1283e20` produced 20 of those 25
objects. The last five exposed the following problems.

| Translation unit | Fix |
| --- | --- |
| LiveRegMatrix | Recognize qualified template declarations |
| VarLocBasedImpl | Use the required prefix iterator operation |
| DAGCombiner | Look up an unscoped enumerator through a class object |
| SelectionDAGISel | Consider a conversion to a function pointer in a call |
| CodeGen/SanitizerBinaryMetadata | Defer a constructor body in an unused default argument |

A single MSVC Release driver built from the sources at `4ebfe734`
compiled all 25, including the other 20, using their original response
files. Its SHA-256 was
`548b9708eda5526a59c020df31df6ffe8cd0f7e211066b993bb0db454441b262`.
The replay checked the source paths, source and response file hashes,
AMD64 COFF headers and object hashes. The objects totaled 112,847,555
bytes. Serial compilation took 1,199.4 seconds, including 142.7 seconds
for SLPVectorizer. This leaves the rest of the clean build and the
behavior of the linked clients to verify separately.

### LLVM linking and archives

Use the two [Ninja configurations](#configuring-llvm-with-cmake-and-ninja)
above. The [comparison driver](../tests/llvm_cmake_check.py) exercises
the IR linker, extractor, differential checker, archiver and object
copier.

```powershell
$tools = "llvm-as", "llvm-dis", "llvm-mc", "llvm-readobj", "llvm-objdump", "llvm-ar", "llvm-objcopy", "llvm-link", "llvm-diff", "llvm-extract"
cmake --build build-win/llvm-cf --parallel 2 --target $tools
cmake --build build-win/llvm-cl --parallel 2 --target $tools
python -B tests/llvm_cmake_check.py --build build-win/llvm-cf --reference build-win/llvm-cl --suite link archives --json build-win/llvm-link-archives.json
```

An incremental experiment combined the 19-tool build with objects
and libraries from subsequent cfcpp builds of the same LLVM checkout.
It linked the five additional clients. The cfcpp-built TableGen
generated four option tables identical to the cl reference tables.
This experiment used multiple compiler revisions.

The IR comparison matched seven successful invocations and three
rejections. The COFF and archive comparison matched seven successful
invocations and two rejections. Neither comparison had a raw difference.
Both assemblers produced identical COFF for the call fixture. All four
caller and assembler combinations returned 42. All eight additional
executions with processed objects and archives also returned 42 with
cl and cfcpp callers.

The [pipeline checks](../tests/llvm_pipeline.py) can also run the optimizer,
X86 code generator and JIT. Keep the tools from the preceding step.

```powershell
cmake --build build-win/llvm-cf --parallel 2 --target opt llc lli
cmake --build build-win/llvm-cl --parallel 2 --target opt llc lli
python -B tests/llvm_cmake_check.py --build build-win/llvm-cf --reference build-win/llvm-cl --suite codegen jit --json build-win/llvm-execution.json
```

On LLVM `f26360f2`, the incremental X86 build matched cl in all 14
command comparisons, including three rejections. All eight calls across
the two sets of generated objects and archives returned 42. The JIT
build needed another 15 C++ objects recompiled with `64ef134a`. After
the atomic checks, the regenerated link libraries differed only by the
removal of `atomic.lib`. Both builds of `lli` ran the IR fixture at
`-O0` and `-O2` with exit status 42 and empty output on both streams.
These incremental checks reused objects from several cfcpp revisions.
They cover 27 clients, with a separate clean build needed to verify a
single compiler and library revision.

## Assembling and inspecting LLVM outputs

For the additional consumers use an X86-only Release x64 configuration.
The following commands use the LLVM source at `f26360f2`. Run the two
[object builds](#complete-support-and-demangle-archives) again with the
new `$tree` before running the last command. Keep the source, configuration,
SDK, compiler and project headers fixed for the whole run.

```powershell
cmake -S ../llvm/llvm-project/llvm -B build-win/llvm-x86 -G "Visual Studio 18 2026" -A x64 -DLLVM_TARGETS_TO_BUILD=X86 -DLLVM_ENABLE_ASSERTIONS=OFF -DLLVM_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_BENCHMARKS=OFF -DLLVM_ENABLE_DIA_SDK=OFF
cmake --build build-win/llvm-x86 --config Release --target llvm_vcsrevision_h LLVMSupportBlake3 --parallel 2
$tree = @('--source','../llvm/llvm-project','--build','build-win/llvm-x86')
python -B tests/llvm_objects.py @tree --target cl --objects build-win/x86-host --json build-win/x86-host.json
python -B tests/llvm_objects.py @tree --bin build-win/bin --target x86_64-windows-msvc --windows-sdk --gnu-atomics --c-compiler cl --objects build-win/x86-cf --json build-win/x86-cf.json
python -B tests/llvm_tablegen.py @tree --bin build-win/bin --objects build-win/x86-cf --report build-win/x86-cf.json --reference-objects build-win/x86-host --reference-report build-win/x86-host.json --output build-win/x86-tools --json build-win/x86-tools.json --dump-tools --ir-tools --compile-jobs 2
```

Use fresh directories for another configuration. `--dump-tools` enables
`--object-tools`, which enables `--all-tools`, `--mc-x86` and `--bitcode`.
`--ir-tools` can run separately and enables `--bitcode`. Both new options
use LLVM's native PDB reader. Leave DIA off for these runs. The Microsoft
ATL headers on this host require structured exception handling that
cfcpp does not implement. Choose one to four compiler processes per
component with `--compile-jobs` (default one). The largest memory budgets
remain serial. The harness verifies project references,
archives and generated inputs before use. Both sets of object readers
consume the same eight Release objects from the separate C and MASM
project, plus the revision header. The C++ compilers build their own
libraries, generators and tools. The five C source files compiled with
cl in the [Support archive](#complete-support-and-demangle-archives)
remain a separate dependency.

A single-revision Windows run at `4d1d6d9a` used C++20 and O0. Each
toolchain compiled 489 additional units beyond Support and Demangle,
built 26 archives and linked nine tools. The two builds agreed on the 73
generator commands, the five basic client suites, all 345 bitcode
invocations and all 165 object and resource checks below. The X86 COFF
program returned 42 with both callers and both assemblers. These results
cover selected LLVM tools with the documented build configuration.
Building all of LLVM and running its lit suite remain open.

The expanded run at `292efd14` used the same cfcpp executable throughout
on LLVM `f26360f2`, with the native PDB reader and DIA disabled. For each
toolchain the report records 786 additional compilations beyond Support
and Demangle, 36 archives and 17 linked programs. It completed all 73
generator commands, all five basic client suites and all four combinations
of assembler and caller for the generated COFF program. Each program
returned 42. The five Support C sources and the shared C and MASM inputs
described above still came from the host toolchain.

| Additional comparison | Observations | Raw differences |
|---|---:|---:|
| Bitcode reader | 345 | 0 |
| Object and resource tools | 165 | 0 |
| Symbols, disassembly and source lookup | 159 | 0 |
| IR and profiles | 106 | 0 |
| Assembler directory, including successful disassembly | 734 | 1 |
| Bitcode directory, including successful disassembly | 508 | 0 |
| Bitcode analyzer | 115 | 0 |

The raw difference was the variable metadata address described below.
The report records the differing bytes, repeat runs and classification.

* [llvm-mc](../tests/llvm_mc.py) assembles x86-64 source with a
  call, stack allocation and unwind directives into a COFF object. At
  `4ccd4960`, both builds matched on 32 minimal and 41 full generator commands, including nine
  X86 tables. Four additional register-info files matched too. All 13
  llvm-mc comparisons matched. Both assemblers emitted the same COFF
  object and both C++ callers linked with each object and returned 42.
* [llvm-dis](../tests/llvm_bitcode.py) uses Core and BitReader to process
  every top-level upstream Bitcode fixture in three modes. At `4ccd4960`
  the complete build covered 115 files. The tools agreed on 324
  successful reads and 21 rejections, including stdout and stderr.
* [Object and resource tools](../tests/llvm_inspect.py) compare resource
  output, archives, objects, relocations, symbols and unwind information.
  A reference downcast through an iterator had selected a converting
  constructor and returned a dangling reference. Rebuilding the iterator
  definitions with `6273fd86` restored the missing COFF symbol output.
  The development comparison across compiler revisions matched 142
  llvm-readobj, 10 llvm-size, 9 llvm-strings and 4 llvm-rc commands. This
  includes 34 upstream inputs and common COFF and PE fixtures. The reader's
  XCOFF unwind routine calls `llvm_unreachable` unconditionally. Eight
  exploratory invocations of that routine differed and are outside the
  165 comparisons. XCOFF headers, sections, symbols, relocations and
  needed libraries remain in the comparison.
* [Additional clients](../tests/llvm_clients.py) exercise llvm-nm,
  llvm-objdump, llvm-symbolizer, llvm-as, llvm-cat, llvm-bcanalyzer,
  llvm-profdata and llvm-cxxmap. The single-revision build reproduced
  the earlier development comparisons of 159 symbol and disassembly checks, 106 IR
  and profile checks and 115 bitcode analyzer checks. The llvm-as link
  exposed a missing out-of-class defaulted constructor for an explicitly
  instantiated AnalysisManager. Recompiling the provider with the fix
  in `a978303b` resolved the external reference.
* Both builds of the 17 tools passed 776 top-level Assembler and Bitcode
  `.ll` files to llvm-as on stdin. Both accepted 466, emitted identical
  bitcode and agreed on llvm-dis output. Both rejected 310. One verifier
  diagnostic in `autoupgrade-invalid-name-mangling.ll` included an address
  of an unresolved metadata node. The report retains the raw difference
  and the rerun hashes. It flags address variation only when each build
  varies on repetition and the remaining bytes and repeated-node identities
  agree. These whole-file probes do not execute the LLVM lit directives.

A completed report has `complete` set to true. A client-only comparison
or a partially written run cannot establish a full build from one revision.
The harness currently builds selected tools from the Visual Studio project
metadata. It does not build the entire LLVM project.

## Linking a closed LLVM program

The [client](../tests/llvm-program.cpp) exercises multiword integers,
byte searches, UTF validation and repair. The [driver](../tests/llvm_program.py)
checks the source and object digests in the reference report, archives
all 176 cl objects and links a reference executable. Each cfcpp run
independently compiles the client, `APInt.cpp`, `StringRef.cpp`,
`SmallVector.cpp`, `MemAlloc.cpp`, `JSON.cpp` and `ConvertUTF.cpp`
to seven CFIR files. Only those files and the normal runtime enter
the cfcpp link. Use a new directory for the reference objects.

```powershell
python -B tests/llvm_objects.py --source ../llvm/llvm-project --build ../llvm/build --target cl --objects build-win/llvm-cl --json build-win/llvm-cl.json
python -B tests/llvm_program.py --source ../llvm/llvm-project --build ../llvm/build --bin build-win/bin --reference-objects build-win/llvm-cl --reference-report build-win/llvm-cl.json --standards 20 23 26 --json build-win/llvm-program.json
```

With LLVM `f26360f2150e`, compiler SHA-256 prefix `76d39aa876d4`
and the driver at `40530478`, both Windows x64 targets passed all
three editions at O0 and O2. Each of the 12 executables emitted the
same 784,537 bytes as cl. The 70,658 lines per configuration include
4,608 integer rows over widths 1 through 512, 257 string comparisons,
65,536 byte pairs, one UTF validation count and 256 repairs. LINK
reported LNK4210 on the six MinGW ABI links. All executables ran.

This run uses [IR reachability](status.md#program-reachability) to omit
unreferenced definitions before object generation. It leaves ordinary
archive linking as an independent check. A separate JSON parser client
with 13 IR units still required 16 definitions, including stream and
error handling routines, after selection. It did not execute.

Use `--profile containers` with the same program driver for the
[SmallVector and StringMap client](../tests/llvm-containers.cpp).
This profile uses `NDEBUG` for the client and the cfcpp Support units.
The client linked against the reference archive supplies the expected
bytes. With compiler SHA-256 prefix `9027d6916bfa`, each of the 12 builds
matched all 2,561 output lines, or 36,934 bytes per executable.

A larger JSON parse link at `663afa5a` used 23 Support units including
`Signals.cpp`, `Process.cpp` and `Threading.cpp`. The remaining three
unresolved references were `fs::status`, `fs::remove` and
`windows::UTF8ToUTF16` from the Windows path implementation.
That link did not produce an executable.

Use `--profile json` with the same driver to build the
[parser client](../tests/llvm-json.cpp) with 24 Support files. This
includes `Path.cpp` and supplies the previous three definitions. Like
the container profile it uses `NDEBUG` and the installed SDK. The
driver links the SDK import libraries for console operations, known
folders, COM memory management and Windows error reporting. The
LLVM code in the tested program comes entirely from cfcpp IR.
The cl reference links against the separately checked 176-object archive.

At `0a2d2944` the profile checks 512 objects containing escaped Unicode,
an embedded null, a Boolean and numbers, 64 array depths around the
largest unsigned 64-bit integer, and 16 malformed inputs. It compares
every output byte including the line, column and byte offsets in the
parser diagnostics. The C++20 GNU ABI trial with compiler SHA-256 prefix
`ec48849aaccd` passed at O0 and O2. Both executables matched the 592
lines and 24,466 bytes from cl. LINK reported LNK4210. This trial does
not require every unreferenced definition in the library to link.

A fresh build with compiler SHA-256 prefix `414a64af1f25` matched cl in
all twelve configurations across C++20, C++23 and C++26, both Windows
ABIs and O0 and O2. Each executable produced 592 lines and 24,466 bytes
with SHA-256 `308b7a098a78b41318e1eeb45a78c2b9797ec8776776b779dcb1d038194ccead`.
The test uses `--gc-ir` and checks a linked subset of Support. Linking
the complete archive remains open.

## Windows library and layout checks

Hosted Windows headers provide UCRT-backed bounded string and memory
operations, with wide versions and optional C++ array extent deduction.
`_CRT_SECURE_CPP_OVERLOAD_SECURE_NAMES=0` disables those overloads.
The [native tests](../tests/windows.py) cover overlapping moves, null
length probes, tokenization, truncation and explicit sizes. Bound checks
and invalid parameter handling belong to the active CRT. The
[environment test](../tests/abi/msvc_environment.cpp) covers the ownership
of narrow and wide environment copies when the process updates or deletes
a variable. Hosted native `<cstdlib>` and `<stdlib.h>` read `_environ`
and `_wenviron` through UCRT accessors. The narrow and wide tables can
move after an update. In a program with narrow startup, call `_wgetenv`
before enumerating the wide table. The mixed-object test compares the
addresses of both pointer slots across the cl and cfcpp boundary.

Defining `_CRT_DECLARE_NONSTDC_NAMES=0` hides the `environ` alias.
Defining `_CRT_BEST_PRACTICES_USAGE` without
`_CRT_V12_LEGACY_FUNCTIONALITY` hides the table macros, leaving the
two accessors available. Freestanding and VM builds omit this interface.

The same hosted headers expose `__argc`, `__argv` and `__wargv` through
the UCRT pointer accessors. The mixed-object test checks that both
compilers see the same slots. A narrow startup need not initialize the
wide argument table. The SDK's direct-global declaration switch changes
the declarations only. The bundled import library targets the accessor
functions exported by `ucrtbase.dll`.

The bundled headers and SDK agree on the UCRT `_Mbstatet` definition.
[Mixed objects](../tests/abi/msvc_mbstate.cpp) pass and return the state
by value and reference. This checks field layout and ABI spelling.
Resuming an incomplete multibyte sequence with a different converter
remains unverified. The [stream test](../tests/abi/msvc_file.cpp)
passes `_iobuf*` between translation units using the shared CRT. It
writes a byte, seeks and reads it under both provider choices. Both
mixed tests passed 48 executions each, covering three standards,
two optimization levels, two link orders and both choices for the SDK
include paths on the cfcpp side.

Microsoft extension mode accepts `__declspec(restrict)` on functions
returning pointers. It checks the declaration but makes no aliasing
assumption for optimization.

With Microsoft extensions, `__declspec(noalias)` is accepted on functions
without using it for optimization. Standalone GNU `packed` attributes
on records and data members affect layout, including class template
instantiation and semantic image imports. A nested type's internal
layout and base class alignment remain independent. Combinations with
other GNU attributes, target-specific bit-field packing and unaligned
access on other machines need more work. Nine LLVM ProfileData files
that used the packed spelling compiled after `64be950e`.

The configured LLVM DIA reader includes ATL headers that still require
`__try` and Windows structured exception handling. Disabling DIA in a
separate LLVM configuration changes the set of translation units and
cannot demonstrate DIA support.

## System headers and layout

Use `-I` for project headers and `-isystem` for additional system
directories before the bundled headers. `-idirafter` adds a fallback
after the normal system search. Repeated options retain their order
within each group. The corresponding request arrays are
`project.system_include` and `project.after_include`.
The order matters when trying the MSVC and Windows SDK headers. The
MSVC compatibility mode does not imply support for the full SDK.

* An empty `throw()` specification in a Windows system header has
  non-throwing semantics. The frontend recognizes it after macro
  expansion. Ordinary source still diagnoses this removed spelling.
* Windows x64 preserves `__unaligned` in types, overloads, class
  templates and imported aliases. Fourteen [decorated symbols](../tests/abi/msvc_unaligned.cpp)
  matched MSVC. Eight mixed-object executions exercised a pointer
  displaced by one byte. Conditional expressions joining aligned and
  unaligned pointers and some multilevel conversions can still differ
  from MSVC.
* [Anonymous structs](../tests/abi/msvc_anonymous.cpp) in structs and
  unions have physical storage. Injected fields use the enclosing
  offsets, including in pointer-to-member expressions and designated
  initialization. Six decorated symbols matched MSVC and eight
  mixed-object executions passed. Support is limited to data members.
  Anonymous struct definitions in declaration-only module images and
  MSVC's more permissive initialization order remain open.
* C compatibility headers can expose templates in a nested C++ linkage
  block even when included inside `extern "C"`. The wrapper checks
  passed 78 compilations across the three editions. The 312 checks on
  the VM, Windows, Linux and Darwin configurations were syntax checks.
  They do not demonstrate native execution on every host.
* The [builtin inventory](builtins.md) includes `__builtin_offsetof`.
  The expression uses the target's field layout. It does not turn
  arbitrary null pointer member access into a constant expression.

The Windows profiles also accept unnamed record types with their own
declarators in anonymous unions. Their contents remain accessible only
through those members. `__declspec(deprecated)` accepts the optional
message on supported declarations without emitting a warning. The
bundled headers expose the UCRT case-insensitive narrow and wide string
comparisons. SDK declarations used by the clock, wait and path code
were checked before and after the bundled library headers.

### Windows type identifiers

On both x64 Windows targets, `-fms-extensions` accepts
[`__declspec(uuid(...))`](https://learn.microsoft.com/en-us/cpp/cpp/uuid-cpp?view=msvc-170)
on classes, unions and enumerations.
[`__uuidof`](https://learn.microsoft.com/en-us/cpp/cpp/uuidof-operator?view=msvc-170)
and `_uuidof` accept a type or an unevaluated expression. They produce
a const lvalue of type `_GUID`. Include a GUID definition for member
access. A pointer or an array can designate its element type. A class
template specialization without its own UUID can obtain one unique
identifier from type arguments. Different identifiers are ambiguous.
A typedef attribute alone does not assign an identifier to the original type.

Without `_MSC_VER`, the SDK can leave `DECLSPEC_UUID` empty. The
[LLVM object probe](../tests/llvm_objects.py) sets
`'-DDECLSPEC_UUID(x)=__declspec(uuid(x))'` in SDK mode. This keeps
interface identifiers available to
[`IID_PPV_ARGS`](https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-iid_ppv_args)
without claiming an MSVC version. The [object test](../tests/abi/msvc_uuid.cpp)
links MSVC and cfcpp providers and consumers in both directions. It
checks the bytes, address identity and lack of operand evaluation.
Semantic module images preserve canonical UUIDs and reject malformed values.

The [SDK client](../tests/abi/windows_sdk.cpp) includes `windows.h`
before and after the C++ headers. It calls the performance counter,
clock, path and wait APIs and tests comparison categories, atomic
waits, a random engine and floating-point formatting. Neither order
requires undefining the SDK's `NULL`, `near`, `small` or SAL macros.
The client uses `NOMINMAX` and `WIN32_LEAN_AND_MEAN`.

## Windows declarations

### Class parameters and CRT ownership

On the Microsoft x64 target the caller owns constructed class arguments
until control passes to the callee. A function definition requests the
destructor implementations for its by-value parameters, including member
subobjects, even when a client only takes the function address. Access is
checked at the call. The [mixed test](../tests/abi/msvc_parameter_cleanup.cpp)
keeps two parameter types incomplete in the client and counts actual
destructions of a third type. Reference and pointer parameters do not
request this cleanup. The GNU target retains caller cleanup.

Hosted Windows headers expose `_strdup` and `_wcsdup` through UCRT.
Set `_CRT_DECLARE_NONSTDC_NAMES=0` before inclusion to suppress the
legacy aliases. In C++26, `strdup` still denotes the standard binding.
The [allocation test](../tests/abi/msvc_string_alloc.cpp) duplicates
narrow and wide strings and frees the results across both compiler
boundaries with the shared CRT. Each mixed test passed 24 executions
across three language modes, two optimization levels, two provider
choices and two link orders. Separate runs on both x64 targets checked
empty strings, embedded nulls and mutation of the original buffers.

The [C time test](../tests/abi/msvc_time.cpp) checks the name and layout
of the shared calendar types. The freestanding formatter leaves `%z` and
`%Z` empty when zone information is unavailable. Cross-compiler time zone
databases and independent CRT heaps remain outside these checks.

### Wide character descriptors and C header extensions

On Windows `wctype_t` is `unsigned short` and `wctrans_t` is `wchar_t`.
Hosted native programs use the UCRT property and mapping values. The
[object test](../tests/abi/msvc_wctype.cpp) passes both kinds of
descriptor between cl and cfcpp. It passed in both directions with both
link orders at `-O0` and `-O2`. The [SDK test](../tests/abi/windows_sdk.cpp)
checks both header orders. The bundled UCRT import list supplies these
symbols for the GNU ABI. For the blank property, the library uses
`iswblank` on a horizontal tab because the UCRT mask alone omits it.
The VM retains the project's character classification tables.

[Windows tests](../tests/windows.py) also exercise these interfaces on
both x64 ABIs.

* `<cstdlib>`, `<stdlib.h>` and `<process.h>` expose the UCRT path
  constants and `_exit`, which skips registered normal exit handlers.
* `<io.h>` supplies `STDIN_FILENO`, `STDOUT_FILENO` and `STDERR_FILENO`
  when the CRT legacy names are enabled. `<unistd.h>` supplies the same
  values as part of its descriptor interface.
* In C++20 and C++23, `<time.h>` exposes `localtime_r` and `gmtime_r`
  under the legacy name switch. Both use caller-owned buffers. C++26
  makes them available even with `_CRT_DECLARE_NONSTDC_NAMES=0`.
  The Annex K switch changes the separate `_s` signatures.

### Data definitions and builtins

For x64, [selectany](https://learn.microsoft.com/en-us/cpp/cpp/selectany)
data definitions use a separate pick-any COMDAT. Under `-fms-extensions`
the preprocessor supplies `DECLSPEC_SELECTANY` so the SDK's guarded
definition can work without `_MSC_VER`. A prior extern declaration can
carry the attribute. The definition survives unit-level elimination even
when only another object refers to it. The [mixed test](../tests/abi/msvc_selectany.cpp)
checks shared addresses, including an external constant and an out-of-class
static member, with both compilers in both link orders. This leaves
cross-runtime dynamic initialization and destruction open.

`__builtin_frame_address(0)` returns the current frame address.
Only a constant zero is supported. The VM assigns each invocation an
opaque address and rejects evaluation in a constant expression. The
[driver tests](../tests/run.py) exercise recursion, invalid operands,
CFIR verification and native execution on both Windows ABIs.

The front end exposes `__sync_synchronize`, `__sync_val_compare_and_swap`,
`__sync_bool_compare_and_swap`, `__sync_lock_test_and_set` and
`__sync_lock_release` via `__has_builtin`. The supported integer and
pointer operations use the same CFIR atomics as the library. Both
[GNU fetch variants](https://gcc.gnu.org/onlinedocs/gcc/_005f_005fsync-Builtins.html)
cover add, subtract, AND, OR, XOR and NAND. Arithmetic wraps at the
object width. Pointer increments are measured in bytes. The
[update tests](../tests/programs/sync-updates.cpp) exercise signed
and unsigned boundaries, argument evaluation, narrow NAND, pointer
offsets and contended updates. The compare-exchange loop also supplies
Microsoft Interlocked arithmetic. The tests do not imply coverage of
the separate GNU `__atomic_*` family.

Windows `generic_category().message()` derives portable descriptions
from the [errc list](../lib/c++/include/__cf/errc_values). The
[reference test](../tests/abi/windows_errors.cpp) compares values from
−1 through 155 on both x64 targets in addition to checking the Win32 and
Winsock mappings. The C runtime still supplies `strerror`.

For Windows targets, an explicit SDK or user include directory takes
precedence over the bundled [sys/types.h](../lib/runtime/windows/include/sys/types.h).
The header supplies the UCRT spellings `_ino_t`, `_dev_t` and `_off_t`.
The file offset type is 32 bits. The nonstandard aliases also include
a pointer-sized signed `ssize_t` as a cfcpp extension. Defining
`_CRT_DECLARE_NONSTDC_NAMES=0` omits those aliases. The bundled extension
directory is absent on other targets and with `-nostdinc`.

The Windows [extension headers](../lib/runtime/windows/include) declare
UCRT descriptor I/O, file sharing, file status, directory operations
and aligned allocation. The [status layouts](../lib/runtime/windows/include/sys/stat.h)
distinguish the width of the timestamps from the width of the file
size. The `unistd.h` compatibility header supplies a small set of
descriptor and directory operations on the Windows CRT. POSIX process
and signal APIs are outside this subset.

At `e1fdc7ff`, the [descriptor program](../tests/abi/windows_descriptors.cpp)
checks a wide path, file sharing conflicts, a shared descriptor position
above 8 GiB without growing the file, binary and text pipes, aligned
allocation and the caller's packing state. With the `ffaa91bc` build
it ran successfully 12 times across the two x64 profiles, three language
modes and both optimization levels. MSVC ran the same source six times.
Six Windows ARM64 cross-links produced ARM64 PE images. Execution on
ARM64 remains unverified.

Hosted Windows builds expose the UCRT function `strerror_s` through
`<cstring>` and `<string.h>`. [Native tests](../tests/windows.py) check the
terminator and bounds and compare the message against `strerror` in the
current locale. These headers cover only part of the SDK.

Both Windows x64 profiles provide the UCRT time conversion functions
through `<ctime>` and `<time.h>`. The normal Microsoft signatures take
the destination first. Defining `_CRT_USE_CONFORMING_ANNEX_K_TIME=1`
before inclusion selects the reversed order and pointer return. The
tests compare results to `_gmtime64_s` and `_localtime64_s`, including
negative timestamps. The installed UCRT accepted one second before
the Unix epoch. The tests use a much earlier timestamp for a definite
range error.

The x64 [native checks](../tests/windows.py) also exercise `_fpclass`,
`_fpclassf`, `_umul128` and `__umulh`. The classification functions
come from the UCRT. The multiplication functions share the library's
unsigned high-half product. Support for these declarations does not
imply that the bundled headers can replace the entire SDK.

Both x64 targets accept the Microsoft
[sized integer types](https://learn.microsoft.com/en-us/cpp/cpp/int8-int16-int32-int64),
including the single-underscore spellings. Plain `__int8` is `char`.
Use `signed __int8` for `signed char`. The
[Microsoft profile](https://learn.microsoft.com/en-us/cpp/cpp/data-type-ranges)
uses eight-byte size and alignment for `long double`, which remains a
distinct C++ type. The MinGW profile reserves 16 bytes. In both profiles
arithmetic uses binary64. Avoid mixing MinGW extended precision with this
representation at an object boundary.

The [x64 convention](https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention)
applies to `__cdecl`, `__stdcall`, `__fastcall` and `__thiscall`, including
callback types. Preprocessing preserves these spellings. The compiler
accepts `__inline` and `__forceinline` as `inline` and accepts
`__restrict` on pointers without assuming that they do not alias.

The [vector calling convention](https://learn.microsoft.com/en-us/cpp/cpp/vectorcall)
is distinct in both x64 Windows profiles. The frontend preserves
`__vectorcall` and `_vectorcall` in function types, member pointers,
template deduction and semantic module interfaces. CFIR checks direct
calls and carries the convention on indirect calls. The first six
argument positions can use XMM0 through XMM5 for scalar floating-point
arguments. Later stack arguments keep their original positions.
The [mixed object check](../tests/abi/msvc_vectorcall.cpp) calls both
ways at two optimization levels and in both link orders, including
callbacks and non-static and static members.

Microsoft C++ names encode the calling convention. C linkage and Windows
GNU use the `@@` suffix with the argument byte count rounded separately
to x64 slots. As with Clang 19 targeting Windows GNU, two C++ functions
that differ only in the calling convention of a nested callback type
can produce the same Itanium name. Avoid that overload set on this
profile.

The [aggregate test](../tests/abi/msvc_vectorcall_aggregate.cpp) crosses
the same boundary with one to four packed `float` or `double` elements.
Scalar parameters reserve their positional registers first. A homogeneous
aggregate can use several remaining XMM registers even if their numbers
are not consecutive. If the complete aggregate will not fit, the caller
passes an address in its original slot. A later argument may still use
the remaining registers. The test also covers nested records, arrays,
bases, unions, mixed fields, member functions and callbacks.

CFIR uses a pointer to hold each aggregate. For a register return it
uses a destination pointer in slot zero, with no corresponding machine
argument. The encoder transfers the members through XMM0 to XMM3.
A larger result uses an actual return buffer. The verifier checks each
layout against the fixed signature and the result type. The two test
files together passed 16 mixed executions with cl. Variadic vectorcall
is rejected.

### Microsoft intrinsic vectors

The [128-bit](../tests/abi/msvc_simd.cpp) and [wide-vector](../tests/abi/msvc_simd_wide.cpp)
clients exercise the Microsoft `intrin_type` declarations, ordinary
returns, member functions, vectorcall arguments, homogeneous vector
aggregates, register exhaustion and stack alignment. A direct register
result uses XMM0, YMM0 or ZMM0 according to the declared width. A normal
member call can instead need an actual return buffer after `this`.
Module images preserve the intrinsic type and CFIR describes the vector
width and register convention.

At `681154ee` the two clients passed 16 mixed executions with cl and
another 16 caller/provider executions with cfcpp alone across both x64
profiles. This host ran the 128- and 256-bit paths. It lacks AVX-512.
The 512-bit paths compiled and linked, and COFF disassembly contained
ZMM loads and stores. Their execution, arbitrary intrinsic functions and
the full ABI for nontrivial aggregates remain open.

The supported [`__declspec`](https://learn.microsoft.com/en-us/cpp/cpp/declspec)
attributes include `thread`, `noreturn`, `noinline` and `align(n)`. Use a
power of two up to 4096 for alignment. The same layout rules apply as
for `alignas`. The optimizer currently leaves function calls out of line.

Both x64 Windows targets support
[`__pragma`](https://learn.microsoft.com/en-us/cpp/preprocessor/pragma-directives-and-the-pragma-keyword)
with a parenthesized token sequence. Standard `_Pragma` takes a string
literal. The two operators and `#pragma` share the same handlers.
[`push_macro`](https://learn.microsoft.com/en-us/cpp/preprocessor/push-macro)
saves the definition of a macro by name, including an undefined state.
[`pop_macro`](https://learn.microsoft.com/en-us/cpp/preprocessor/pop-macro)
restores the most recent saved state of that name. An unmatched pop
produces a warning and leaves the definition alone.

## Structure packing

The [pack pragma](https://learn.microsoft.com/en-us/cpp/preprocessor/pack)
accepts 1, 2, 4, 8 and 16 bytes. `pack(push, name, n)` saves the current
setting and selects `n`. A named `pack(pop, name)` also removes intervening
entries. `pack()` restores the target default without clearing the stack.
`pack(show)` reports the current setting. A malformed directive or a pop
without a matching entry produces a warning.

```cpp
#pragma pack(push, wire, 1)
struct Item {
  char tag;
  int value;
};
#pragma pack(pop, wire)
static_assert(sizeof(Item) == 5 && alignof(Item) == 1);
```

Packing limits natural alignment. Explicit alignment on a member or a
containing class still applies. A packed member of class type keeps its
internal layout. The setting at the member declarator's comma or
semicolon applies even inside a template. Preprocessed output and both
[module representations](../tests/modules.py) preserve these settings.

On both x64 Windows targets a zero-width field immediately after a
nonzero bit-field ends its allocation unit and can raise the alignment
of the structure. A zero-width field following an ordinary member has
no effect. See the [GCC x86 Windows rules](https://gcc.gnu.org/onlinedocs/gcc/x86-Options.html#index-mms-bitfields)
and [Microsoft bit-field layout](https://learn.microsoft.com/en-us/cpp/cpp/cpp-bit-fields).

The [mixed-object test](../tests/abi/msvc_pack.cpp) exercises packed
arguments, results, nested arrays, bit-fields and data member pointers.
It also checks three details observed with MSVC 19.52. A derived member
can occupy the tail padding introduced by an alignment on a base class.
A union bit-field reserves its unit without increasing the alignment of
the union. Reducing packing inside a class can reduce the final stride
at the closing brace while preserving a larger `alignof`. For a shared
interface, keep the setting fixed throughout each definition.

## Linking

In an x64 Developer PowerShell with the Windows SDK installed, follow the
[build instructions](../README.md) and try the two-compiler test directly.

```powershell
cl /nologo /std:c++20 /permissive- /MD /c tests/abi/msvc.cpp /Fobuild-win/peer.obj
build-win/bin/cfcpp --target=x86_64-windows-msvc -std=c++20 tests/abi/msvc.cpp build-win/peer.obj -o build-win/mixed.exe
build-win/mixed.exe
$LASTEXITCODE  # 42
```

The hosted MSVC target uses the SDK console startup and dynamic CRT
libraries on Windows. CMake records the linker and the x64 library paths
from the toolchain environment so the driver can also run in a regular
PowerShell session. Use `--ld=path` to change the linker. The driver maps
`-Ldir -lpeer` to a library search for `peer.lib`. Both Windows profiles
also pass a bare `peer.lib` through to LINK for library search. Use
`.\peer.lib` to require a file in the current directory. For a separate SDK
tree, `--sysroot=dir` searches `lib`, `lib/x64`, `lib/ucrt/x64` and
`lib/um/x64` below the root. Target headers still come from cfcpp.

The default profile accepts a MinGW sysroot and searches for `libpeer.a`.
Without one, it uses cfcpp's startup and import definitions for UCRT,
Kernel32 and synchronization. Cross-linking the MSVC profile on a
non-Windows host without a sysroot also uses these definitions.
Freestanding executables use the built-in startup without the SDK CRT.
LINK can report [LNK4210](https://learn.microsoft.com/en-us/cpp/error-messages/tool-errors/linker-tools-warning-lnk4210)
for the custom entry point. The driver does not suppress the warning.
Its [startup routine](../src/backend/startup.cpp) walks the initializer
and termination arrays itself. This check covers cfcpp's own objects.
Use the SDK startup when mixing in objects that require VCRuntime.

## Dynamic libraries

Use `-shared` with either x64 target to build a DLL. The default output is
`a.dll`. When the DLL exports symbols, the linker also creates an
[import library](https://learn.microsoft.com/en-us/cpp/build/reference/implib-name-import-library).
For `peer.dll` this is `peer.lib` with the MSVC profile and `libpeer.a`
with the MinGW profile. Override the path with `--implib=path`. Give the
DLL, import library, linker's `.exp` file and inputs distinct paths.

The [two-sided test](../tests/abi/dll.cpp) can be run as follows.

```powershell
$cf = "build-win/bin/cfcpp.exe"
$flags = "--target=x86_64-windows-msvc", "-std=c++20", "-DCPP_API"
& $cf @flags -shared -DPROVIDER tests/abi/dll.cpp -o build-win/peer.dll
& $cf @flags tests/abi/dll.cpp -Lbuild-win -lpeer -o build-win/client.exe
build-win/client.exe
$LASTEXITCODE  # 42
```

Mark functions, global data, methods and static data members with
[`__declspec(dllexport)` or `__declspec(dllimport)`](https://learn.microsoft.com/en-us/cpp/cpp/dllexport-dllimport).
Use an `extern` declaration for shared data in a header, and define it
once on the exporting side. Use C linkage and compatible types across
different C++ ABIs. The MSVC test also exercises overloaded functions,
an instance method and a writable static member across the DLL boundary.

For a named non-local class, put the attribute after the class key,
as in `class __declspec(dllimport) Scale`. As in
[MSVC](https://learn.microsoft.com/en-us/cpp/cpp/using-dllimport-and-dllexport-in-cpp-classes?view=vs-2017),
the attribute applies to member functions and static data, including
those declared after a forward declaration. Omit the attribute on the
members themselves. Imported inline functions can still participate in
constant evaluation. Runtime calls and address loads use the provider's
definitions. The [class test](../tests/abi/dll_class.cpp) checks shared
state, constructors, destructors, inline functions and MSVC clients
taking the addresses of implicit assignment operators. The layout and
calling convention restrictions below apply to DLLs as well.

A client can also build its own virtual function table with
[imported methods](../tests/abi/msvc_virtual_import.cpp). An unadjusted
entry uses the jump supplied by the
[import library](https://learn.microsoft.com/en-us/cpp/build/importing-function-calls-using-declspec-dllimport).
It preserves the receiver, hidden result address, register arguments and
all stack arguments. The [variadic test](../tests/abi/msvc_virtual_varargs.cpp)
passes promoted floats, integers, a pointer and an indirect result across
this boundary. The [secondary base test](../tests/abi/msvc_virtual_adjust.cpp)
also calls through tables built on the other side of the boundary.

CFIR marks these eight-byte code references with `import_thunk`. They
require a declared DLL import with no addend, bounds or subobject path.
The COFF relocation names the function. Plain static relocations to
imports remain invalid, including addresses of imported data.

On the Microsoft profile, layout can change the decoration of a member
when it [overrides an inherited function](../tests/abi/msvc_virtual_override.cpp)
without spelling `virtual`. The final name carries the original import
or export, including for conflict checks on later declarations. The
[multiple base test](../tests/abi/msvc_virtual_adjust_import.cpp)
also uses secondary entries that adjust the receiver and jump through
the DLL slot for an imported override.

The optional IR lists `dll_exports` and `dll_imports` contain decorated
symbol names. Only definitions emit [export directives](https://learn.microsoft.com/en-us/cpp/build/reference/export-exports-a-function)
in [`.drectve`](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#the-drectve-section-object-only).
Clients use `__imp_` slots for direct calls and address loads. Initializing
a global pointer to an imported object or function takes place at startup.
Thread-local imports and exports and constant initialization requiring
these address loads are unsupported.

On Windows without a sysroot both profiles use the SDK's
[DLL startup](https://learn.microsoft.com/en-us/cpp/build/run-time-library-behavior)
for hosted DLLs. A MinGW sysroot must supply `lib/dllcrt2.o`. With
`-nostdlib` or `-ffreestanding`, a DLL defaults to no entry point.
Use `--entry=name` and provide startup code for a DLL that needs
initialization, including when linking separate objects. The
[host test](../tests/windows.py) checks constructor, `DllMain` and
destructor order across repeated `LoadLibraryW` and `FreeLibrary` calls.
Hosted DLL links also supply a strong definition of the image-kind
query used by the TLS callbacks. A separately compiled object can thus
run in either an EXE or a DLL. DLL unload drains the calling thread's
live thread-local objects before static teardown, without leaving a
process-wide UCRT callback pointing into the unloaded image. Use the
cfcpp driver for the final DLL link. Unloading while another thread
still owns objects in the DLL is outside this check.

MSVC builds prepare import libraries under `bin/cfcpp-imports` for
x64 and ARM64. Keep this directory next to the driver to avoid three
extra linker invocations per hosted link without a sysroot. For each
missing library or changed `.def`, the driver generates a temporary
archive for that invocation. Explicit `--resource-dir` and `--ld`
also use the on-demand path. Use `-v` to inspect the linker commands.

## Large objects

The [COFF writer](../src/backend/coff.cpp) selects the header after it
has assigned COMDATs, unwind tables and linker directives to sections.
It uses ordinary COFF through 65,279 sections and switches automatically
to the format of [MSVC /bigobj](https://learn.microsoft.com/en-us/cpp/build/reference/bigobj-increase-number-of-sections-in-dot-obj-file)
above that limit. The object size limit remains 2 GiB.

The [object checks](../tests/backend.py) cover both sides of the cutoff
and a data definition above section 65,535. The [link tests](../tests/msvc.py)
check the weak fallback and its strong replacement. With a function in
section 65,536, the [client](../tests/abi/bigobj.cpp) asks Windows to
locate its unwind entry after unreferenced COMDATs have been discarded.

A weak CFIR function may set `library_fallback` on COFF targets. This
selects `IMAGE_WEAK_EXTERN_SEARCH_LIBRARY` for its [weak external record](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#auxiliary-format-3-weak-externals).
Microsoft LINK can then pull a strong definition from a static library.
A separate object that directly references the symbol still needs a real
definition. [The link tests](../tests/msvc.py) check both object orders
with and without the archive, and check the unresolved direct call.
Ordinary weak functions keep the alias mode used by inline definitions.

CFIR data can mix ordinary eight-byte pointer fixups with four-byte
image-relative integers. Set `rva` to `true` on the latter. The object
writer emits the [PE/COFF](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format)
`ADDR32NB` relocation for the selected x64 or Arm64 machine and the
listing uses `.rva`. The verifier checks signed 32-bit addends and overlap
at the actual field widths. The VM can replay these data offsets against
image base zero. It rejects addresses outside that range.

## Stack unwinding

Both x64 profiles emit [Windows function tables](https://learn.microsoft.com/en-us/cpp/build/exception-handling-x64)
in `.pdata` with unwind codes in `.xdata`. The [COFF writer](../src/backend/coff.cpp)
uses image-relative relocations and associates both tables with the code
when an inline definition goes into a COMDAT. Assembly listings carry the
corresponding `.seh_*` directives.

The [encoder](../src/backend/x64.cpp) probes large allocations one page
at a time before changing RSP. A single allocation instruction and a
fixed stack pointer let Windows recover the caller even partway through
the [prologue or epilogue](https://learn.microsoft.com/en-us/cpp/build/prolog-and-epilog).
The [stack walk test](../tests/abi/unwind.cpp) uses
[`RtlVirtualUnwind`](https://learn.microsoft.com/en-us/windows/win32/api/winnt/nf-winnt-rtlvirtualunwind)
to check live frames, including a shared inline definition and a frame
larger than 512 KiB, at both optimization levels and in both link orders.

The [exception transit test](../tests/abi/msvc_transit.cpp) throws a
class object or an integer in an MSVC callback and catches it in the
MSVC caller. Between them are two cfcpp frames with a large allocation,
aligned locals and register and stack arguments. It checks cleanup order
on the MSVC side and normal calls before and after both exceptions. The
16 executions cover a DLL and a static link, two object orders, two
optimization levels and both profiles.

These cfcpp frames have no handlers or cleanup work. The tables restore
the stack and registers. They do not translate exception objects between
runtimes or run cfcpp destructors during an MSVC unwind. Keep each throw,
catch and any intervening cleanup in the same runtime.

## Notifications and futures at thread exit

At `12f06430`, five programs accounted for 12 timeouts in the
[MSVC reference matrix](standards.md#reference-comparison-at-12f06430).
The same sources were built with cfcpp for both native Windows targets
in C++20, C++23 and C++26 at O0 and O2. All 60 binaries returned 42
on each of 32 runs with a 15-second execution limit. This exercised
[notifications registered during TLS destruction](../tests/conformance/cases/library/condition-exit-nested.cpp),
[destruction order](../tests/conformance/cases/library/condition-exit-order.cpp),
[cross-unit notification](../tests/conformance/cases/library/condition-exit-units.cpp),
[async readiness](../tests/conformance/cases/library/future-async-tls.cpp)
and [deferred promise readiness](../tests/conformance/cases/library/future-exit-order.cpp).
These 1,920 executions sampled the host scheduler. They cannot rule out
other interleavings.

## Path comparisons

```powershell
python tests/path_diff.py --compiler build-win/bin/cfcpp.exe --reference cl --count 20000
```

The [lexical comparison](../tests/path_diff.py) checks both profiles
at O0 and O2. In a run against MSVC 19.52, all 35,734 pairs agreed on
the tested native operations in each configuration. These inputs include
non-BMP names, stream suffixes, drive and network roots and device paths.
No input file needs to exist. Generic strings differed on 12,289 pairs
per configuration. MSVC preserved repeated separators where cfcpp
[collapses them](filesystem.md#paths). The probe checks the spelling
under each rule and reports the difference count.

The conformance runner starts each executable in an empty directory
with its canonical spelling. The case of a parent in `TEMP` can differ
from the on-disk name. Both MSVC and cfcpp preserve the supplied spelling
in `current_path()` and can return a different spelling from `canonical()`.

The host [junction check](../tests/windows.py) creates an NTFS directory
junction to a Unicode name. Both x64 targets read the target, resolve
its file identity and traverse it only with `follow_directory_symlink`.
Removing the junction leaves the target and its payload intact. cfcpp
exposes junctions as `file_type::symlink`. MSVC 19.52 uses a distinct
file type. Creating an NTFS [junction](https://learn.microsoft.com/en-us/windows/win32/fileio/hard-links-and-junctions)
does not establish permission to create symbolic links.

An explicit `\\?\` namespace survives canonicalization. This matters for
[trailing spaces and periods](https://learn.microsoft.com/en-us/windows/win32/fileio/naming-a-file).
In two live NTFS controls, MSVC 19.52 removed the prefix and the result
reopened a different file. The [identity check](../tests/conformance/cases/library/filesystem-exact-name.cpp)
uses `equivalent` to verify the object returned by the
[canonical path](https://timsong-cpp.github.io/cppwp/n4950/fs.op.canonical).
Ordinary Win32 paths can collapse `..` before resolving a junction,
unlike a POSIX walk. The successful symbolic-link path still requires
separate testing on a host with link creation enabled.

## System errors

Use `std::system_category()` for [Win32 errors](https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--0-499-)
and [Winsock errors](https://learn.microsoft.com/en-us/windows/win32/winsock/windows-sockets-error-codes-2).
Use `std::generic_category()` for UCRT `errno`. A system code of 5
(`ERROR_ACCESS_DENIED`) compares equal to `std::errc::permission_denied`.
A generic code of 5 means `std::errc::io_error`.

Both Windows profiles share the [mapping table](../lib/c++/include/__cf/windows_error).
The [MSVC comparison](../tests/abi/windows_errors.cpp) checks the default
conditions of system codes 0 through 15999. Filesystem operations keep
their path-specific translations, including `ERROR_DIRECTORY` to `ENOTDIR`.

Hosted targets convert localized [FormatMessageW](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-formatmessagew)
text to UTF-8, remove trailing line breaks and preserve the calling thread's
last error and `errno`. Missing descriptions fall back to `Unknown error`
followed by the signed code.

## X64 records and variadic calls

Both Windows profiles use the [x64 integer argument slots](https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention)
for eligible one-, two-, four- and eight-byte records. A single
`float` member in a record still uses an integer slot. The
[MinGW C++ tests](../tests/abi/mingw_records.hpp) use the
[Itanium rules for non-trivial calls](https://itanium-cxx-abi.github.io/cxx-abi/abi.html#definitions)
to distinguish transfer constructors and destructors from ordinary
constructors and assignment operators. A MinGW method can return a
small record in RAX. A hidden result buffer precedes the receiver for
larger records. On the Microsoft profile an ordinary non-static class
method receives the record result buffer after the receiver.

The [two-compiler fixture](../tests/abi/varargs.cpp) sends records in
both directions, including an odd size, a fifth argument on the stack,
and repeated pairs and triples in a variadic call. With cl objects the
C linkage checks passed all eight combinations of target and compiler
optimization levels. With Clang 19 MinGW objects all four combinations
of `-O0` and `-O2` passed on Windows, including C++ linkage, member and
free function pointers and move-only records. The previously failing
C linkage case also passed against the same four combinations without
recompiling the Clang objects. Binary compatibility with arbitrary
MinGW class hierarchies and exception runtimes remains open.

The installed [CRT macro test](../tests/abi/msvc_stdarg.cpp) exercises
`va_start`, `va_copy`, `va_arg`, `va_end` and `snprintf`. The x64
Microsoft extension `__va_start` receives the address of a `char *`
cursor. The frontend lowers that operation directly. The
[Microsoft test driver](../tests/msvc.py) counted 14 cl executions,
30 cfcpp MSVC executions and four cfcpp GNU executions across its
header clients. The GNU clients use explicit x64 and `wchar_t` macros
for these C interfaces. Each profile also rejected three invalid uses
of the intrinsic. The earlier fixed summary count for this group was
inaccurate. The driver now counts completed executions by compiler.

The aggregate, argument passing and variadic regression group covered
306 files with the changes through `629a5ed1` and `4b6418d7`. Each of
the VM and both x64 Windows profiles passed 1,364 observations, including
1,198 executions, 151 diagnostic checks and 15 constant-expression cases.
The independent cl run matched 683 of 765 expectations. It accepted 16
negative cases and issued diagnostics at a different line or file for
13 others. There were 38 translation differences in execution cases
and 15 differences at runtime. The latter involve two lifetime tests
with member pointers, two empty base tests and one virtual variadic
call returning a member pointer. GCC 14 and Clang 19 on Linux x64 under
WSL returned 42 for each of those five files in C++20, C++23 and
C++26 mode at each of `-O0` and `-O2`. These 60 results exercise a
different platform ABI.

## Interoperability checks

The [x64 calling convention](https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention)
and [decorated names](https://learn.microsoft.com/en-us/cpp/build/reference/decorated-names)
affect separate stages. The [mixed C++ test](../tests/abi/msvc.cpp)
calls functions in both directions across the object boundary. It covers
namespace and class members, constructors, destructors, overloads,
operators, arrays, references, enum values, function pointers and mixed
integer and floating-point arguments. CTest runs the object and static
library variants at both optimization levels. The [variadic test](../tests/abi/varargs.cpp)
also passes partially consumed argument lists across that boundary.

The [thread-local lifetime test](../tests/abi/msvc_threads.cpp) alternates
registrations from both compilers on the initial thread and two fresh
workers. SDK-linked Microsoft x64 objects use VCRuntime's TLS directory
and register through `__tlregdtor`. The [thread runtime](threads.md#ir-and-target-representations)
handles recursive destruction and normal versus immediate termination.
The [initializer test](../tests/abi/msvc_tls_init.cpp) reads a peer's
namespace-scope variable before calling into its defining object. Both
compilers take turns defining the variable, with both link orders at
O0 and O2. The EXE starts new workers. The DLL also serves a thread
that was already running when `LoadLibraryW` loaded the module.

The driver selects this runtime for a hosted Microsoft profile with the
SDK. Embedders select it explicitly with `CompileRequest::windows_sdk`.
Use consistent runtime settings for all objects in a link.

A [module interface](../tests/conformance/cases/modules/units/global_link_bridge.cppm)
can supply definitions inside an `extern "C++"` block to a
[plain translation unit](../tests/conformance/cases/modules/global-link-bridge.cpp).
In this case the two compilers share no module file. Each compiles one
object, then they trade places. The callback, static member, const method,
nested type, enumeration and class specialization all cross the boundary.
The [mixed-object test](../tests/msvc.py) checks both link orders at
`-O0` and `-O2` (eight executions with MSVC 19.52). The other overload of
`dispatch` stays attached to the named module.

For a named module, the Microsoft x64 encoder uses the primary module
name at the end of a function or data symbol. A type from a different
module carries its own module identifier within the signature. Repeated
identifiers participate in the name back references. A [partition](../tests/conformance/cases/modules/units/native_link_part_values.cppm)
shares the primary module's identity. A [re-export](../tests/conformance/cases/modules/units/native_link_reader.cppm)
keeps the original owner of its parameter types.

The [mixed import tests](../tests/msvc.py) build each interface twice,
using an MSVC IFC and a cfcpp CFMI. The tests remove the provider source
before compiling the next unit. They link every mixed choice of objects
in forward and reverse order at both optimization levels. All 72 runs
returned 42 with MSVC 19.52 on this host. The two compilers each read
their own interface format. The results cover the tested signatures and
ordinary object links. They leave DLL exports of module-attached names,
full RTTI interchange and other compiler versions unverified.

The [template test](../tests/abi/msvc_templates.cpp) puts explicit
instantiations and their callers in separate objects. Each compiler
supplies the definitions in turn, including a shared static data member.
The [name encoder](../src/front/msvc.cpp) uses the primary template's
arguments after substitution and defaulting. Each template-id has its
own back references. A class specialization itself can be referenced
again by index in the enclosing signature. Function template arguments
include types, integral and enum constants, deduced integral constants
and single packs. Empty type and value packs have distinct encodings.
Overload resolution keeps separate template identities even when two
[candidates](../tests/conformance/cases/diagnostics/address-function-split.cpp)
would produce the same decorated name.

The [constant argument test](../tests/abi/msvc_template_values.cpp)
also links explicit instantiations with pointers and references to named
objects, static members, free and static functions, null pointers, and
floating-point values including negative zero. A declaration embedded
in an address argument shares name and parameter back references with
its enclosing template-id. The linkage of a static member follows its
class. Subobject addresses and local symbols still use internal names.

The [structural argument test](../tests/abi/msvc_structural.cpp) exercises
class values in fixed and deduced parameters, including bases, nested
records, arrays, bit-fields, named union alternatives, enums, floating
point members and references to external objects and functions. Two
separately named functions in different compilers return the address of
the same template parameter object. Its external name has a fresh table
of back references. Character arrays still use internal names because
MSVC 19.52 can encode a string literal and an equivalent element list
differently. The [cross-unit case](../tests/conformance/cases/templates/identity-parameter-subobjects.cpp)
checks that these initializers still produce one parameter object in
cfcpp.

The [member and union case](../tests/abi/msvc_structural_members.cpp)
passes structural values containing data member pointers, method
pointers, arrays and anonymous unions. The active union member is part
of the name, even when two alternatives have the same representation.
A method in a structural value uses the declaring function's name.
A data member uses its declaring scope and field name.

MSVC 19.52 stored zero instead of the secondary base displacement in
the parameter objects for [converted members](../tests/conformance/cases/templates/member-object-adjust.cpp).
It also placed the following field four bytes early after a
[null multiple-inheritance method](../tests/conformance/cases/templates/member-object-null.cpp).
The decorated names alone agreed. To prevent the linker from selecting
an incompatible object, cfcpp uses internal names for both the object
and its specialization in these cases and for
[repeated declaring bases](../tests/conformance/cases/templates/member-object-paths.cpp).
These restrictions apply to structural subobjects. A method passed as
a standalone argument has its own encoding.

The [member constant test](../tests/abi/msvc_member_values.cpp)
passes non-static data members and methods as template arguments. It
covers fixed and deduced parameter types, repeated name references,
null method pointers, and methods of single and multiple inheritance
classes. The [adjustment case](../tests/abi/msvc_member_adjust.cpp)
selects the same method through two different non-virtual base paths,
including a further derived class and conversion from a non-throwing
method. The name carries the adjustment for the selected subobject.
Reverse conversions without a matching base path use internal names.
MSVC 19.52 emits the same argument spelling for a null
data member pointer and a first field at offset zero. To preserve
[specialization identity](../tests/conformance/cases/templates/member-value-identity.cpp),
cfcpp keeps the null data member specialization under an internal name.
Do not pass that specialization across a mixed-compiler boundary.

The [C++23 explicit object test](../tests/abi/msvc_explicit.cpp) runs
when the reference compiler advertises explicit object parameters.
MSVC decorates these members like static functions with a `_V` prefix
on the object parameter. That parameter occupies its own back-reference
slot even if a later parameter has the same type. A pointer to such a
function has an ordinary function type. The test covers references,
by-value objects, operators, an explicitly instantiated member template
and both register and indirect returns across the object boundary.

The [calling convention](../src/front/calling.cpp) classifies parameter
and result types separately. Eligible records of 1, 2, 4 or 8 bytes travel
as integers, even when the only member is a float. An empty class still
occupies a register slot. Its return cannot overwrite a
[`[[no_unique_address]]` sibling](../tests/conformance/cases/language/no-unique-result.cpp).
Other records use an aligned copy. On the Microsoft profile a member
with an implicit object receives its class result address immediately
after `this`. Free, static and explicit object functions that need result storage receive its
address first. The mixed tests check both
orders, constructor return values, copy construction and parameter
destruction. User-provided destructors perform member and base cleanup
before returning. The [destructor test](../tests/abi/msvc_destruct.cpp)
checks both link directions with objects and DLLs for non-polymorphic
classes without virtual bases. Layout-sensitive types, including
multiple and virtual inheritance, require separate verification.

The [member function pointer test](../tests/abi/msvc_methods.cpp) uses
the [best-case representation](https://learn.microsoft.com/en-us/cpp/build/reference/vmb-vmg-representation-method)
for complete non-polymorphic classes without virtual bases. A single
inheritance chain needs only a code address. Multiple inheritance adds a
signed 32-bit adjustment to `this`, followed by four padding bytes. The
16-byte form travels indirectly. A function returning it receives the
result address in RCX even on a non-static member call, with `this` in RDX.
The test covers nonzero adjustments, padding, null pointers, cv, reference
and exception specifications, global variables and explicit instantiations.

The [data member pointer test](../tests/abi/msvc_fields.cpp) uses the
same non-polymorphic class subset, excluding unions and classes that
need anonymous union selectors. The Microsoft profile represents
these pointers as signed 32-bit offsets. A null pointer has offset -1.
The first member of a standard-layout class can have offset zero.
Zero-initialization must install null pointers even within nested arrays
and bases, in static storage and when the program runs.

The layout uses four-byte alignment. On MSVC 19.52 a member pointer
between two `char` members occupies bytes 4 through 7 of a 12-byte
record aligned to four bytes. An array has a four-byte stride. The
standalone `alignof` query on a data member pointer reports eight on
that version of MSVC, so avoid using the result to derive a shared
record layout.

The representation is fixed when the pointer type is first formed.
An incomplete class can still select cfcpp's general representation.
Use the same complete class definition on both sides of an interface.
A cast to a shorter representation cannot retain an arbitrary adjustment.
Reversing a base-to-derived conversion works when the adjustment cancels.
Do not use a single-inheritance base pointer to call a derived method
that needs a residual adjustment. The Microsoft profile diagnoses
`reinterpret_cast` between different representations.

The [virtual call test](../tests/abi/msvc_virtual.cpp) exchanges a pair of
abstract base references with MSVC on `x86_64-windows-msvc`. Each vfptr
points at contiguous function pointers. A secondary base can require a
receiver-adjusting thunk. Both directions cover integer and floating-point
parameters, a hidden class result after `this`, stack arguments and writes
through the second base. Constant initializers use the same address point
as runtime construction. The other targets retain their original tables.
The [overload test](../tests/abi/msvc_virtual_overloads.cpp) checks the
order of overload groups, reuse of secondary slots and the receiver of
a qualified call to an override. In one case a single definition serves
two secondary bases. Its ABI receiver is the first of these bases and
the other entry adjusts to that address. These tests use fixed-arity
methods without virtual bases or virtual destructors.

For a Microsoft table, a caller passes the address of the selected
subobject directly. A secondary entry can use a CFIR `adjust_this`
instruction. It occupies an entire local function with the destination's
signature. The signed byte offset in `imm` adjusts one pointer argument,
selected by `extra`. That pointer is in RCX, or in RDX when a hidden result
buffer precedes the receiver. The x64 encoder uses a leaf jump, leaving
the other registers and all stack arguments in place. There is no
additional frame to unwind. Native CFIR replay forwards the original
argument list and result destination.

The [mixed test](../tests/abi/msvc_virtual_adjust.cpp) passes three
different base pointers from one compiler to the other, including a
member-pointer call and a class result. The
[member-pointer result case](../tests/conformance/cases/language/virtual-variadic-member-result.cpp)
checks an indirect return before the receiver. In a separate MSVC 19.52
control the body took the receiver in RDX, but its secondary entry adjusted
RCX. The MSVC-only executable failed the result check. Keep that case
separate from the mixed results. Variadic overrides requiring a covariant
return adjustment remain unsupported.

The [array allocation test](../tests/abi/msvc_array_delete.cpp) allocates
in one compiler and calls `delete[]` in the other, across object files
and DLLs. For elements with a nontrivial destructor, Microsoft x64
stores the leaf count at the allocation address and reserves the larger
of eight bytes and the element alignment before the first element.
Two and three dimensions use a flattened count. The tests cover empty
arrays, reverse destruction, sized and unsized class deallocation, and
alignment up to 64 bytes.

Keep arrays of trivially destructible elements with only a sized class
`operator delete[]` within one runtime. In the
[three-element case](../tests/conformance/cases/language/class-new-array-size.cpp),
MSVC 19.52 passed the size of one element. cfcpp retains the count and
passes the full allocation size as required by
[expr.delete](https://timsong-cpp.github.io/cppwp/n5050/expr.delete).

The [virtual destruction test](../tests/abi/msvc_virtual_delete.cpp)
exchanges objects between MSVC and cfcpp in both directions, with
directly linked objects or a provider DLL. The scalar deleting destructor adjusts a
secondary pointer before destroying the complete object. Its flags
distinguish an explicit destructor call (0), ordinary delete (1) and
globally qualified delete (5). The test checks the size and address
received by a class-specific deallocation function, including an implicit
override in a larger derived class.

The [scalar virtual-base test](../tests/abi/msvc_virtual_base_delete.cpp)
uses a secondary vfptr in a shared base that precedes its arm.
The [array test](../tests/abi/msvc_array_delete.cpp) adds a diamond,
a virtual arm, nested arrays and over-aligned elements. At both
optimization levels these tests together passed 16 mixed object runs,
eight mixed DLL runs and eight cfcpp-only DLL runs.

A nonempty Microsoft array with a virtual destructor dispatches
through the deleting slot of the first leaf element. This keeps
destruction of shared bases in the provider, including any private
construction tables used to switch the active class. The entry
recovers the allocation from the first complete element, runs
destructors in reverse order and selects class or global deallocation
(flags 3 and 7). The zero-count path has no vfptr to read. It releases
storage directly with the deallocator selected by the expression.

[Separate allocation and deallocation](../tests/abi/msvc_array_release.cpp)
also exercise an out-of-line member defined only by the client.
This fixture links both objects into one image. A provider DLL on its
own would lack the client's definition. When a provider does not
itself use the member, a COFF library fallback keeps that entry
optional for scalar-only programs.

MSVC 19.52 differed in two native controls. In the [zero-length case](../tests/conformance/cases/language/class-new-virtual-array-global.cpp)
it called the class deallocator even with globally qualified delete.
The [throwing destructor case](../tests/conformance/cases/language/class-new-virtual-array-throw.cpp)
also differed on cleanup. Propagating C++ exceptions between
runtimes remains outside the verified scope. See the
[non-virtual base layout notes](layout.md#non-virtual-bases-on-microsoft-x64)
for empty base and RTTI limitations.

A freestanding translation unit can emit a deleting destructor without
spelling `new` or `delete`. The compiler introduces the implicit global
deallocation declarations before selecting that entry. The
[two-unit test](../tests/conformance/cases/language/class-new-virtual-units.cpp)
defines the constructor and destructor in one unit and deletes through
a secondary base in the other. This uses the freestanding allocation
library without requiring a CRT `free` symbol.

Each translation unit has [implicit global allocation and deallocation
declarations](https://timsong-cpp.github.io/cppwp/n5050/basic.stc.dynamic).
A private inclusion of `<new>` in another unit can supply a definition
without hiding these overloads. This matters when a
[secondary deleting destructor](../tests/conformance/cases/modules/implicit-storage-secondary.cpp)
is compiled without the header and the client includes it.
The opposite include order also permits [taking the address of the
allocator](../tests/conformance/cases/modules/implicit-storage-paddress.cpp).
A private header does not make [placement overloads](https://timsong-cpp.github.io/cppwp/n5050/new.delete.placement),
`std::nothrow` or `std::align_val_t` visible to the importer.

The [RTTI test](../tests/abi/msvc_rtti.cpp) passes a live object through
its primary and secondary base pointers. The SDK build of
`x86_64-windows-msvc` emits a complete object locator at `vfptr[-1]`,
image-relative class and base records and a writable type descriptor.
The locator's self-reference identifies the provider's image even across
a DLL boundary. A typed cast uses
[`__RTDynamicCast`](https://learn.microsoft.com/en-us/cpp/c-runtime-library/rtdynamiccast?view=msvc-170)
in pointer mode. A failed reference cast then throws within the caller's
runtime. The test checks both provider directions, downcasts, cross-casts,
null results, `dynamic_cast<void*>`, equality and hashing of `typeid`
results. The object stays owned by its provider. On this target cfcpp's
`type_info::name()` returns the decorated spelling at run time.

The [virtual hierarchy test](../tests/abi/msvc_virtual_rtti.cpp)
covers a shared diamond, two distinct roots, a secondary vfptr inside
a shared base and a mix of private and public paths. The Microsoft
hierarchy records each path in declaration order. A vbtable slot
selects the last shared base. A separate displacement selects the
subobject within it. Access through either path can make a shared
base visible without making a private edge public.

The [construction test](../tests/abi/msvc_virtual_construction.cpp)
calls a consumer from the arm's constructor and destructor. The two
outer classes move the shared base in opposite directions. Both
compilers recovered the active object from the primary and secondary
vfptrs using the signed construction displacement. These two tests
passed 16 mixed object runs, eight mixed DLL runs and eight cfcpp-only
DLL runs across the two optimization levels. Construction with a
moved vfptr and no displacement field still uses private tables.

In a separate MSVC 19.52 comparison, 47 of 48 locator and base-list
observations matched at each optimization level. For one trailing
empty base MSVC produced byte 7 for a direct conversion and byte 8
in the RTTI descriptor. cfcpp uses byte 7 for both. See the
[language test](../tests/conformance/cases/language/rtti-virtual-empty-tail.cpp)
for the remaining mixed-compiler limitation.

Source execution with `--run` can use the Microsoft data layout
without linking VCRuntime. The exception matcher and constant
evaluator retain private type records.

The [virtual base constructor test](../tests/abi/msvc_virtual_ctor.cpp)
separates the constructor definition from the caller that constructs a
complete object or a base subobject. For classes with non-polymorphic
virtual bases the [Microsoft x64 entry](../src/front/calling.cpp)
accepts one extra 32-bit argument. MSVC 19.52 places it last for fixed
parameters and immediately after `this` for a variadic constructor,
consistent with [Clang's Microsoft ABI](https://github.com/llvm/llvm-project/blob/main/clang/lib/CodeGen/MicrosoftCXXABI.cpp#L1457-L1476).
Only a nonzero value initializes the shared storage. Delegation and
copy or move construction preserve that choice. The two paths have
independent cleanup state and share the parameter bindings.

Both compilers took turns defining the constructor at both optimization
levels. Eight mixed object links and four mixed DLL links ran successfully.
The four cfcpp-only DLL runs also checked the separate base entry on
`x86_64-windows-gnu`. Constructors using private vfptrs inside a virtual base
still require cfcpp on both sides.

The [virtual base destructor test](../tests/abi/msvc_virtual_dtor.cpp)
checks the same division of work during destruction. For the supported
Microsoft layouts `??1` destroys members and non-virtual bases.
Importing a class also brings in the `??_D` complete-object destructor.
Importing just its destructor leaves virtual base destruction to the
client. An MSVC client can supply its own `??_D` in a COMDAT.

When linking ordinary objects, cfcpp uses a separate complete entry
so its [function-try-block](../tests/conformance/cases/language/units/virtual_dtor_handler.cc)
can catch exceptions from virtual bases. A COFF weak external searches
for that definition, including in a static library, before using a
client-generated wrapper around `??1`. The [archive test](../tests/msvc.py)
and [two link orders](../tests/windows.py) check replacement exceptions
within cfcpp. The mixed DLL and object tests check normal cleanup,
including a shared diamond, with no exception crossing the runtime
boundary.

In the corresponding 21 two-unit and diagnostic cases, MSVC 19.52
accepted five cases involving deleted or inaccessible virtual base
destructors. The handler case returned 13 and the
[throwing destructor](../tests/conformance/cases/language/virtual-dtor-replacement.cpp)
returned 31. Both expected 42. That accounts for 21 differences in
63 reference observations across the three language modes. GCC 14 and
Clang 19 matched all 21 expectations in C++20 mode.

The [virtual inheritance test](../tests/abi/msvc_virtual_bases.cpp)
keeps object lifetime in the provider. Both compilers read and modify
the same virtual base with non-virtual and virtual arms, a secondary
vbptr, a packed member and an array stride. A separate class has
both a vfptr and a vbptr. MSVC 19.52 and cfcpp passed eight mixed
object runs with both link orders, four mixed DLL runs and four
cfcpp-only DLL runs at the two optimization levels. This checks
[shared base access](layout.md#virtual-base-class) independently of
cross-compiler constructor signatures, virtual-base RTTI, deletion and
[construction displacements](https://learn.microsoft.com/en-us/cpp/build/reference/vd-disable-construction-displacements?view=msvc-170).

The [empty virtual base test](../tests/abi/msvc_virtual_empty.cpp)
checks pointer identity and array indexing for a terminal base, a
packed pair and an arm whose two bases coincide only in some complete
objects. The Microsoft profile follows the MSVC 19.52 vbtable offset
for a terminal empty virtual base even when it equals the object size.
This ABI convention can place the address beyond the last byte of
the complete object described by
[`intro.object`](https://timsong-cpp.github.io/cppwp/n5050/intro.object#10).
For a [same-type member and base](../tests/conformance/cases/language/virtual-base-empty-distinct.cpp)
cfcpp preserves distinct addresses. GCC 14 and Clang 19 agree.
MSVC 19.52 placed both at byte 16, so exchanging this particular
layout with MSVC remains unsupported. The separate mixed test passed
eight object-file runs, four mixed DLL runs and four cfcpp-only DLL
runs across both optimization levels.

The [polymorphic test](../tests/abi/msvc_virtual_polymorphic.cpp) adds
an override without a leading vfptr, a new virtual member, a secondary
vfptr inside a virtual base and a covariant return through a diamond.
The consumer calls through the provider's tables, checks null returns
and writes through the second element of three arrays. This passed
eight mixed object runs, four mixed DLL runs and four cfcpp-only DLL
runs with MSVC 19.52 and cfcpp at both optimization levels. A separate
comparison of 240 sizes, alignments and offsets matched MSVC at both
cfcpp levels. The compiler's [construction tables](layout.md#virtual-base-class)
and member-function pointer encoding for these classes are private.
The mixed test passes ordinary object pointers across the boundary.

The [descriptor test](../tests/abi/msvc_typeid.cpp) compares and hashes
18 types in both compiler directions. These include arrays with known
and unknown bounds, function types with exception specifications, nested
templates and pointers to members. MSVC 19.52 distinguishes a top-level
const array from its unqualified type in a separate
[language test](../tests/conformance/cases/language/rtti-array-function.cpp).
cfcpp removes this qualification as required by
[`expr.typeid`](https://timsong-cpp.github.io/cppwp/n4950/expr.typeid)
and [`basic.type.qualifier`](https://timsong-cpp.github.io/cppwp/n4950/basic.type.qualifier).
Type identity for such arrays can differ across the compiler boundary.

The [function try block test](../tests/abi/windows_try.cpp) compiles a
constructor and destructor separately from a client that defines a
throwing member destructor. It checks cleanup, rethrow and replacement
exceptions in both object orders under both Windows x64 profiles.
The [pointer test](../tests/conformance/cases/language/catch-pointer-units.cpp)
independently compiles the throwing functions and their handlers. It
checks type matching across object files, virtual and non-virtual
adjustments and nested pointer qualification. Each pair ran with
both link orders and optimization levels on both x64 profiles.
All objects in these exception tests use cfcpp's runtime.

```powershell
ctest --test-dir build-win -R 'windows|msvc' --output-on-failure
python tests/abi.py --compiler build-win/bin/cfcpp.exe --reference cl --targets x86_64-windows-gnu x86_64-windows-msvc
```

The Microsoft name encoder falls back to cfcpp's internal names for
unsupported signatures, including constrained function templates and
structural arguments outside the tested subset. Keep these specializations,
other member pointer representations, untested virtual layouts, virtual
destruction, untested RTTI layouts, exceptions and standard library
objects on one side of the compiler boundary. Neither profile
promises general binary compatibility with another C++ library.
