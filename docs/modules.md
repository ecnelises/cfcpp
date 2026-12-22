# Modules, Header Units, and Independent Compilation

When using the [geometry example](../examples/modules), first run `make -j4` and `export PATH="$PWD/build/bin:$PATH"` in the repository root directory. The following commands allow the driver to resolve import relationships. The caller can specify the file using the module before the provider.

~~~sh
d=examples/modules
cfcpp-scan-deps --format=full "$d"/*.cpp "$d"/*.cppm
cfcpp-check --matrix "$d"/*.cpp "$d"/*.cppm
cfcpp --run --json "$d"/*.cpp "$d"/*.cppm
cfcpp-fe --target=vm "$d"/*.cpp "$d"/*.cppm |
  cfcpp-opt -O2 - | cfcpp-vm --json -
~~~

`geometry:point` exports the point and dot product. The primary interface `geometry` forwards partitions via `export import :point;`. The `module geometry;` in the implementation unit implicitly imports the primary interface. The consumer simultaneously imports C++23's `std` to verify the dot product at compile time and outputs `Twice the area is 42` at runtime.

## Step-by-step build

The following Bash command compiles four object files on x86-64 Linux, where each interface and its corresponding object file use the same set of target and language options.

~~~sh
d=examples/modules
mkdir -p build/geometry
cfcpp -O2 -c "$d/point.cppm" -o build/geometry/point.o --module-output build/geometry/geometry-point.cfmi
cfcpp -O2 -c "$d/geometry.cppm" --module-path build/geometry -o build/geometry/geometry.o --module-output build/geometry/geometry.cfmi
cfcpp -O2 -c "$d/area.cpp" --module-path build/geometry -o build/geometry/area.o
cfcpp -O2 -c "$d/main.cpp" --module-file=geometry=build/geometry/geometry.cfmi -o build/geometry/main.o
cfcpp build/geometry/{main,geometry,area,point}.o -o build/geometry/triangle
build/geometry/triangle
~~~

* Use `cfcpp --precompile input.cppm -o M.cfmi` when requesting the interface individually. You can also write `--precompile` as `--emit-bmi`, which omits `-o` and writes the result to standard output.
* `--module-path=dir` looks up `M.cfmi`. The partition `M:P` uses `M-P.cfmi` in the directory. Explicit paths use `--module-file=M=path` or `--module-file=path`. Options can be repeated, and the driver also accepts `-fprebuilt-module-path=` and `-fmodule-file=`.
* Interfaces loaded via options participate only in semantic analysis; the object file containing the definition must be provided at link time. Treating `.cfmi` as a positional argument can also require code generation for that unit from this image. When merging CFIR across units, the units requiring code generation must still be listed individually.
* `cfcpp-scan-deps` Outputs the P1689 rules based on the preprocessed source file. It permits dependencies that have not yet been built, which is suitable for generating task ordering. The compilation phase emits diagnostics when encountering missing modules, circular imports, or duplicate providers.

## Files and Visibility

`cfcpp.bmi/1` is the JSON interface format. The top-level record contains `standard`, `target`, `freestanding`, the module name `module`, the list of exported names `exports`, and `units` arranged in dependency order. Experimental mode also retains baseline drafts and proposal selections. During import, the language mode, target, interface name, file index, import edges, and declarations are verified. Each unit stores source locations via a file table and preprocessed tokens, and re-establishes types, templates, function bodies, and constants in the current compilation context. This allows the consumer to be translated independently after the original interface file is deleted.

The file contains non-exported implementation details and source paths, where private fragments only control accessibility; treat it as a build artifact containing source code information. The format uses the lexical category numbers of this version, and it is recommended to regenerate the file when upgrading across versions.

When directly importing a header unit, a separate preprocessing environment is used. After the import directive ends, the valid macro definitions from the header unit are visible. Repeated imports and diamond imports track the same identity and `#define` of `#undef`. Declarations imported via named modules do not carry these macros. Since C++23, `import std;` and `import std.compat;` provide the currently implemented standard library namespace interfaces and additional global C interfaces, respectively. Header and imported forms of interfaces share entities.

## Current limitations

* Module link names use cfcpp's own naming and symbol rules. It is not possible to read BMIs from other toolchains, and cross-module ODR, attachment rules, internal linkage entities, and complex template instantiation contexts have not yet been fully handled.
* Text headers are merged by the file path of the record during import. The handling of redirected `#line`, different macro configurations for the same file, and interleaved includes remains to be verified. Gaps still exist in the preprocessing syntax of module declarations and import directives, as well as in the macro history boundaries.
* Standard modules are built from the implemented target header files. Feature macros record the module feature version, and standard headers that are not provided as well as missing overloads remain absent. You can check the availability of individual header files using `cfcpp-check --headers`.
* [Module clause test cases](../tests/conformance/cases/modules) verify positive examples and required diagnostics. [Tool tests](../tests/modules.py) additionally check image replay, independent linking, option incompatibility, corrupted metadata, and macro import.
