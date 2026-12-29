# cfcpp

cfcpp is an experimental C++ compiler that translates source code to machine code. It includes its own frontend, middle end, native code generator, checked virtual machine, and target standard library. The tools communicate through command-line interfaces, JSON, and object files. The default language mode is C++23.

**Full C++20, C++23, and C++26 conformance is still pending.** The [standards review](docs/standards.md#deciding-when-to-claim-support) separates tested behavior, draft references and header availability. [Implementation and verification status](docs/status.md) lists known limitations by feature.

The [C++ semantics roadmap](docs/ROADMAP.md) links the requirement inventory, frontend design and analysis VM plan. To compare template choices, try the [specialization trace](docs/future.md#comparing-specialization-decisions). To compare thread schedules, [explore and replay two atomic writers](docs/protocol.md#thread-schedule-analysis).

## Quick start

Building requires a host compiler and standard library with C++23 and `std::expected` support. The test suite and sysroot tools require Python 3.11 or later. cfcpp translates target programs independently of GCC, Clang, and the LLVM frontend, optimizer, code generator, and assembler.

On x86-64 Linux and Apple Silicon macOS, use GNU Make and POSIX tools. Development uses GCC 14 or Apple Clang 21. Native linking on Linux requires GNU ld and the glibc development files.

~~~sh
make -j4
export PATH="$PWD/build/bin:$PATH"
cfcpp --version
cfcpp -std=c++23 -O2 examples/records.cpp -o build/records
./build/records
cfcpp --run --json examples/records.cpp
~~~

On x64 Windows, open an x64 Developer PowerShell with MSVC, the Windows SDK, CMake 3.28+ and Ninja. The following builds the tools and named modules and runs the host tests.

~~~powershell
cmake -S . -B build-win -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build-win --parallel 4
ctest --test-dir build-win -j 2 --output-on-failure
.\build-win\bin\cfcpp.exe -std=c++23 -O2 examples/records.cpp -o build-win/records.exe
.\build-win\records.exe
.\build-win\bin\cfcpp.exe --run --json examples/records.cpp
~~~

The Windows driver uses the configured MSVC linker by default. Use `--ld=path` to select another linker and `-shared` to build an [x64 DLL and import library](docs/windows.md#dynamic-libraries). Run the Python tools as `python build-win/bin/cfcpp-verify.py` and `python build-win/bin/cfcpp-sysroot.py`.

Select `--target=x86_64-windows-gnu` or `--target=x86_64-windows-msvc` for Windows x64. The default on an x64 Windows host is the GNU profile. `cfcpp-cl` selects the MSVC profile and accepts [a subset of CL options](docs/windows.md#driver-options). See the [Ninja toolchain](cmake/cfcpp.cmake) for C++ projects using CMake.

The [CMake build](CMakeLists.txt) splits the compiler into layered library targets (`cfcpp_base`, `cfcpp_ir`, `cfcpp_front`, `cfcpp_engine`, `cfcpp_backend`) and, with MSVC, upstream Clang or GCC providing dependency scanning, builds layered C++23 named module libraries (`cfcpp_base_modules`, `cfcpp_ir_modules`, `cfcpp_front_modules`, `cfcpp_backend_modules`, `cfcpp_engine_modules`, `cfcpp_tools_modules`, and the `cfcpp_modules` umbrella) exporting `cfcpp.base` (`:core`, `:project`, `:observe`), `cfcpp.ir` (`:model`, `:analysis`, `:vm`), `cfcpp.front` (`:pp`, `:ast`, `:reflection`, `:odr`, `:parser`, `:modules`, `:lower`), `cfcpp.backend` (`:object`, `:codegen`), `cfcpp` (`:engine`, `:protocol`), and `cfcpp.tools` (`:fs`, `:link`).

For example, with Clang and Ninja, use the following commands.

~~~sh
cmake -S . -B build-cmake -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build-cmake
ctest --test-dir build-cmake --output-on-failure -R "embedding|backend_module|frontend_module|providers_module|reflection_module|native_module|pipeline_module|protocol"
~~~

[records.cpp](examples/records.cpp) sorts records by priority and uses the label to break ties. The native program prints the following output.

~~~text
1 lime
3 apple
3 olive
~~~

`--run --json` executes the program in the standalone VM. On success, the tool exits with status 0 and reports the program's return value in the `result` field. Try `45` from [sum.cpp](examples/sum.cpp) and `42` from [geometry.cpp](examples/geometry.cpp). When the tool reports a diagnostic, check its nonzero exit status and the JSON on standard error. Run `make install PREFIX="$HOME/.local"` to install to a custom prefix. Add `DESTDIR` for a staged installation. Keep `bin/` and `lib/cfcpp/` together when moving an installation.

The [streams and locales](docs/streams.md) example sums the transactions on each line and prints the total with digit grouping. Run `printf '%s\n' '"North pier" 1200 42 -8' | cfcpp --run --stdin=- --json examples/streams.cpp` to verify it in the VM.

## Tools and data flow

| Tool | Input and output |
|---|---|
| `cfcpp` | Preprocesses, checks semantics, emits the frontend tree, optimizes, generates object files, links, or runs in the VM |
| `cfcpp-fe` | Converts C++ source to CFIR with types, source locations, and target information |
| `cfcpp-opt` | Reads CFIR to verify structure and types, analyze control flow, or optimize it |
| `cfcpp-verify` | [Checks integer CFIR refinements](docs/verification.md) and exports SMT-LIB queries and JSON counterexamples |
| `cfcpp-codegen` | Converts CFIR to native object files, machine-code listings, or VM images |
| `cfcpp-vm` | Executes CFIR or VM images and reports runtime errors, with [JSON Lines batch execution](docs/vm.md#batch-execution) |
| `cfcpp-scan-deps` | Emits P1689 rules or a `--format=full` report with file and include paths |
| `cfcpp-check` | Checks source in the selected language mode or audits standard headers against a draft |
| `cfcpp-sysroot` | Lists, downloads, and verifies glibc development environments for supported Linux targets |

For an in-process check or checked run, build the [C++23 engine](docs/engine.md) with `make core`. The [one-shot JSON protocol and C ABI](docs/protocol.md) accept a self-contained project, report source spans and support replay. Try `cfcpp --request examples/requests/range-23.json | cfcpp --replay`. Tools can read the source analysis output in `cfcpp.front/1` format. Replayable compilation stages exchange data in `cfcpp.ir/1` format. See [loop.json](tests/ir/loop.json) for an example.

~~~sh
cfcpp --emit-ast examples/sum.cpp > build/sum.front.json
cfcpp-fe --target=vm examples/sum.cpp > build/sum.cfir
cfcpp-opt --verify build/sum.cfir
cfcpp-opt --analyze build/sum.cfir > build/sum.cfg.json
cfcpp-opt -O2 build/sum.cfir | cfcpp-vm --json -
cfcpp-fe --target=aarch64-linux examples/sum.cpp |
  cfcpp-opt -O2 - |
  cfcpp-codegen -c - -o build/sum-arm.o
cfcpp-scan-deps --format=full examples/records.cpp
cfcpp-check --matrix examples/sum.cpp
cfcpp-check --headers -std=c++26 > build/headers.json
~~~

Run `cfcpp --help` for available options. The `-std=c++20`, `-std=c++23`, and `-std=c++26` modes use [N4861](https://timsong-cpp.github.io/cppwp/n4861/), [N4950](https://timsong-cpp.github.io/cppwp/n4950/), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/) respectively. Select [experimental mode](docs/future.md) explicitly with `-std=future`. It uses C++26 as its baseline. Pass `--proposal=P1280R0`, `--proposal=P1280R1` or `--proposal=P1280R2` to try one revision of integer width literals. All proposals are off by default.

By default, the compiler parses some inline definitions in the target library on demand. Use `--eager-library` during library development to check unused inline definitions too. `--headers` and `--emit-ast` automatically use full parsing. Diagnostics for user headers and the main source file follow the usual rules.

The [module example and interface format](docs/modules.md) show how to scan, precompile, import, and link four source files. Run `cfcpp --run --json examples/modules/*.cpp examples/modules/*.cppm` to try the example.

The [coroutine example](docs/coroutines.md) shows lowering from the semantic tree to CFIR, suspension and resumption, frame ownership, and verification commands.

Run `cfcpp --run -std=c++23 examples/generator.cpp` for an [in-order binary tree traversal](examples/generator.cpp). The program combines nested `std::generator` calls, `ranges::elements_of`, and `views::take` to print the first four values. See [polymorphic memory resources](docs/memory-resources.md) for allocator and pool behavior.

## Targets

| `--target` | Output | Linking and current execution coverage |
|---|---|---|
| `x86_64-linux` | ELF64 | Native GNU ld and glibc |
| `aarch64-linux`, `riscv64-linux` | ELF64 | ld.lld, QEMU user mode, and target glibc |
| `aarch64-darwin` | Mach-O | Native Apple ld and libSystem on Apple Silicon. Cross-host tests use ld64.lld and Unicorn. |
| `x86_64-windows-gnu`, `aarch64-windows` | COFF and PE32+ | link.exe or lld-link, MinGW-w64/UCRT-oriented imports, native x64 execution and Unicorn |
| `x86_64-windows-msvc` | COFF and PE32+ | [Microsoft x64 ABI subset](docs/windows.md), MSVC and Windows SDK libraries, native mixed-object tests |
| `wasm64` | WebAssembly Memory64 | [Experimental freestanding modules](docs/wasm.md), single-threaded |
| `vm` | Verified VM image | cfcpp-vm. See [VM semantics and limitations](docs/vm.md) |

Use `-c` to generate native cross-target object files. For a WebAssembly module, run `build/bin/cfcpp --target=wasm64 examples/records.cpp -o build/records.wasm` and `node scripts/wasm.mjs build/records.wasm`. Linux cross-linking requires a matching runtime environment. Programs that only perform computation can use `-ffreestanding`. Windows and cross-host Darwin builds have minimal import declarations. Full startup runtimes and third-party C++ ABI interoperability still need separate verification. See the [cross-target execution guide](tests/conformance/README.md).

### Apple Silicon macOS

With Xcode or the Command Line Tools selected, `make -j4` builds the host compiler. The driver accepts `arm64-darwin` and `arm64-apple-darwin` and reports `aarch64-darwin`. It uses system `ld` by default. Both Mach-O objects and assembly target macOS 11.0. Hosted links use `--sysroot`, an existing absolute `SDKROOT` directory, or the macOS SDK found by `xcrun`. Automatic SDK discovery applies only to linking. If no SDK is found, the bundled libSystem text stub provides a limited fallback.

~~~sh
make darwin
make darwin DARWIN_FLAGS='--ld=/path/to/llvm/bin/lld'
build/bin/cfcpp --ld=/path/to/llvm/bin/ld64.lld examples/records.cpp -o build/records
~~~

`make darwin` checks startup, thread-local storage, clocks and assembly, then exercises mixed objects from Apple Clang and cfcpp. Each `--ld` in `DARWIN_FLAGS` adds a linker to both sets of tests. The ABI report is written to `build/abi-darwin.json`.

The driver selects the Darwin flavor when given the generic `lld` binary. Native freestanding executables still load libSystem through dyld. The restricted stub exposes only the thread-local bootstrap. `-nostdlib` omits that dependency, so the caller must supply any libraries the linker requires.

The optional [browser Worker experiment](docs/worker.md) compiles the frontend and checked interpreter themselves with Emscripten. It supports local checks and runs using the same JSON requests as the C API.

## Development and verification

Open `build/review.html` locally to filter the C++20, C++23 and C++26 requirements by clause, support status or evidence. The [audit guide](docs/audit.md#combine-measurements) describes how to add VM results, compiler comparisons, third-party libraries and source coverage.

The [EDG comparison guide](docs/edg.md) covers frontend-only checks and native Linux execution. EDG results can be recorded separately from GCC and Clang results.

The [builtin audit](docs/builtins.md) tracks compiler dependencies of the target library and how to compare portable bit counts against the intrinsic path.

~~~sh
make -j4 roadmap
make protocol
make wasm
make inventory INVENTORY_FLAGS='--html build/review.html'
make builtin-audit
make -j4 test TEST_FLAGS=--strict
make future
make numeric
make string-edits STRING_FLAGS='--native'
make bitset BITSET_FLAGS='--native'
make abi ABI_REFERENCE=clang++-19
make verify-ir
make verify-storage
make unicode
make -j4 style
~~~

`test` runs clause tests on the VM and the build host, along with driver, frontend, object file, executor, and oracle regressions. Cross-target tests need additional linkers, emulators, and target runtimes. `future` checks the experimental mode separately. `numeric` uses an independent rational oracle and floating-point differential tests. `string-edits` verifies [strings and overlapping edits](docs/strings.md). `abi` checks [variadic calling conventions in both directions](docs/varargs.md). `unicode` checks [Unicode 15.1 data and NFC](docs/unicode.md). It downloads UCD.zip from the official Unicode site by default, or runs offline with `UCD_ARCHIVE`. `style` requires clang-format and clang-tidy. See the [clause testing guide](tests/conformance/README.md) and [coding conventions](docs/coding-style.md) for commands and help interpreting the results.

The repository uses the Git SHA-256 object format. To verify a repository restored from a complete bundle, run the following commands.

~~~sh
git clone -b main cfcpp.bundle cfcpp
git -C cfcpp rev-parse --show-object-format
git -C cfcpp fsck --full
~~~

A bundle contains commits and refs. When cloning from a local bundle, Git sets the bundle path as the new repository's `origin`. The original project remote is [ecnelises/cfcpp](https://github.com/ecnelises/cfcpp.git).

## License

cfcpp is licensed under the [Apache License, Version 2.0](LICENSE).
Third-party data retains its own terms. The Unicode character tables
and CLDR time zone mappings use the [Unicode License v3](licenses/Unicode.txt).
See the [time zone](docs/chrono.md) and
[character encoding](docs/multibyte.md) documentation for IANA data sources.
