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

## Incremental native build

The [incremental builder](../scripts/build_modules.py) scans the source
set, compiles providers before importers and keeps reusable objects,
definition indexes and interfaces under the build directory. Run the command twice to see
which units can be reused. With unchanged inputs, the second invocation
of the builder links the same four objects.

~~~sh
python3 scripts/build_modules.py --bin build/bin --build-dir build/incremental \
  -O2 -o build/incremental/triangle examples/modules/*.cpp examples/modules/*.cppm
build/incremental/triangle
~~~

Use `--json` for per-unit actions, reasons and output paths. Use
`--module-file NAME=PATH` to supply an existing interface when the
provider is outside the source set. An external provider must supply
its own link definitions where needed. Omit `-o` to check and publish
the build artifacts without linking. The default dialect is C++23. The driver accepts the target,
sysroot, resource directory, language profile, optimization level and
preprocessing options listed by `--help`.

Each invocation repeats the dependency scan. The full scan adds header
units and their transitive includes to `files`, records conditional
inclusion and embedding results in `queries`, and reports the resource
directory. The queries also capture the expanded values of `__DATE__`
and `__TIME__`. The builder assigns one epoch to all subprocesses.
Set `SOURCE_DATE_EPOCH` to keep those values stable across invocations. Refer to the [scan implementation](../src/front/deps.cpp)
for the distinction between full scans and P1689 output. The builder
compares file contents, compiler binary, flags, scan results and imported
interface contents. A missing or changed artifact also causes a rebuild.
An edit to a partition can affect the enclosing module and its importers.
Unrelated sources remain reusable. Standard module imports additionally
track the compiler's standard headers and draft manifest.

The builder emits **import-only** interfaces. It rebuilds the provider
when its private module fragment changes. If the import image stays
identical, all consumers can keep their objects. The
[tree test](../tests/incremental.py) builds 31 named interfaces plus a
consumer. A private definition change rebuilds one object. A change in a
leaf's public token sequence rebuilds the leaf, its four ancestors and
the consumer. Both edits affect the linked result.

For each local unit, the builder saves a [definition index](#compare-independently-compiled-definitions)
beside its object and reports its path in `definitions`. It compares
changed and reused units together, including on builds without a link.
A [conflict](../tests/incremental.py) leaves the previous objects,
indexes, interfaces, manifest and executable in place. If an index is
missing or changed, the builder regenerates the affected unit. External
interfaces provide no such index to the builder.

Compilation is serial. A temporary directory holds changed artifacts
until compilation, any requested link and the second input scan succeed.
The tool publishes each file by replacement and writes the manifest last.
On POSIX hosts a lock serializes writers to the same directory. Keep a
build directory per configuration for reuse across switches. This
builder handles a local source set with one flag set. It always runs a
requested link because it does not track external linker inputs.

## Named modules with CMake and Ninja

Use the [native toolchain file](../cmake/cfcpp.cmake) with CMake 3.28
or newer and Ninja. List interface units and interface partitions in a
`CXX_MODULES` file set. Implementation units are ordinary sources.

~~~cmake
cmake_minimum_required(VERSION 3.28)
project(Example LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
add_library(calc STATIC)
target_sources(calc PUBLIC FILE_SET CXX_MODULES FILES api.cppm detail.cppm)
target_sources(calc PRIVATE compute.cpp)
add_executable(answer main.cpp)
target_link_libraries(answer PRIVATE calc)
~~~

CMake runs `--scan-deps --scan-object <object>` once per source.
`-o` names the P1689 report. With `-MD` or `-MMD`, the same preprocessing
pass writes header dependencies using `-MF` and `-MQ`. Ninja can then
rescan a source when an included file changes the set of imports.
CMake supplies `-x c++-module`, `-fmodule-output=` and `-fmodule-file=`
in Clang-style response files. Files with the resulting `.pcm` suffix
contain cfcpp interfaces and require a compatible cfcpp reader.

The [incremental test](../tests/driver_cmake_modules.py) covers public
file sets across targets, a re-exported partition, an implementation
unit, conditional imports, a missing interface and a failing scan
followed by a successful retry. It checks both program results and the
exact set of rebuilt objects. CMake does not perform the independent
definition comparison of the project builder.

## Compare independently compiled definitions

`--odr-output=FILE.cfodr` records the source locations, token spellings,
resolved names, default arguments and subobject selections used by the
[definition index](SEMANTIC-ARCHITECTURE.md#compare-definitions-across-source-units).
For classes using [Microsoft x64 virtual base tables](layout.md#virtual-base-class),
the optional `layout.vbtable` array gives one slot per shared base in
initialization order. Slots start at one and form a permutation.
Two virtual bases can have the same offset. Only an entry in this
prefix may designate the end of the complete object. An invalid
slot or inconsistent vbptr position gives `E.odr.image`.
Two different valid layouts for one definition give `E.odr.layout`.

The output is optional with `-c` and `-fsyntax-only`. For example, these
two files have the same inline definition but disagree on the spelling
of a nested default.

~~~sh
d=tests/conformance/cases/diagnostics
cfcpp -std=c++23 -fsyntax-only "$d/units/odr-nested-chain.cc" --odr-output=first.cfodr
cfcpp -std=c++23 -fsyntax-only "$d/odr-nested-chain.cpp" --odr-output=second.cfodr
cfcpp -std=c++23 -fsyntax-only first.cfodr second.cfodr
~~~

The last command reports `E.odr.ifndr.default` at the inner template-id
and refers to both declarations supplying its default. The files can
also be checked alongside new C++ sources or passed to the driver with
objects at link time. The driver reads the indexes first and keeps them
out of the linker's inputs. Object files alone supply no ODR evidence.
Use the same target, language profile, freestanding setting and contract
mode when checking the indexes. `E.odr.image` reports malformed evidence,
`E.odr.target` a target mismatch and `E.odr.dialect` a configuration
mismatch.

A [packing directive](windows.md#structure-packing) outside a definition
can change its ABI while leaving the token sequence intact. The index
also records size, alignment, base size and member positions, including
bit-fields and virtual base links. Different settings that give the same
layout pass. The driver reports `E.odr.layout` at a conflicting definition
and shows the earlier layout in a note. This implementation check is
separate from the standard's no-diagnostic-required cases.

The comparison covers ordinary externally linked class definitions
and corresponding [completed class template specializations](../tests/conformance/cases/diagnostics/odr-layout-template.cpp).
Naming a pointer to an incomplete specialization does not force it to
be instantiated. An older index without layout information can still
supply evidence for the other checks.

For C++26 [injected definitions](https://timsong-cpp.github.io/cppwp/n5050/basic.def.odr),
the index stores an ordered `characteristic` array of member description
identities. An empty array identifies an injected empty class. When a
written definition corresponds to an injected one, or when the descriptions
differ, the driver reports `E.odr.ifndr.injection`. This catches changes
to [annotations](../tests/conformance/cases/diagnostics/odr-injection-annotation.cpp)
or [member names](../tests/conformance/cases/diagnostics/odr-injection-member.cpp)
even at equal size, alignment and field offsets. It accepts different
expressions producing the [same descriptions](../tests/conformance/cases/language/odr-injection-description.cpp).
Regenerate indexes produced before this check to collect that evidence.

The [JSON format](../src/front/odr_image.cpp) `cfcpp.odr/1` is a local
build artifact. It contains source fragments and paths. Keep each index
with the object from the same compilation and regenerate both when
inputs or the compiler change. The reader checks the structure of the
evidence, including the edges between nested defaults. It cannot
establish that an arbitrary index came from the supplied object.
The index neither provides declarations for import nor requires source
replay. In the [engine API](../tests/embedding.cpp), set
`CompileRequest::export_definitions` for one source and save
`Compilation::definition_image`. A later request can set
`definition_files` to project paths and run `Engine::check` without
any source inputs.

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
* When compiling objects or emitting CFIR, options such as `--module-file` supply declarations. Link the provider's object or pass its complete replay `.cfmi` as a positional argument for code generation.
* A source-only `--run` links complete replay images from reachable imports once in dependency order. The VM uses separate translation units so an in-class definition in a named module shares its provider's local state. When passing compiled CFIR or a VM image, supply all required provider definitions explicitly. A declaration-only image or an image missing its private fragment cannot supply those definitions.
* `cfcpp-scan-deps` Outputs the P1689 rules based on the preprocessed source file. It permits dependencies that have not yet been built, which is suitable for generating task ordering. The compilation phase emits diagnostics when encountering missing modules, circular imports, or duplicate providers.

## Files and Visibility

`cfcpp.bmi/1` is the JSON interface format. The top-level record contains `standard`, `target`, `freestanding`, the module name `module`, the list of exported names `exports`, and `units` arranged in dependency order. Experimental mode also retains baseline drafts and proposal selections. During import, the language mode, target, interface name, file index, import edges, and declarations are verified. Each unit stores source locations via a file table and preprocessed tokens, and re-establishes types, templates, function bodies, and constants in the current compilation context. This allows the consumer to be translated independently after the original interface file is deleted.

New images set `export_format` to `cfcpp.exports/1`. The root
`exports` and the individual named dependencies' export lists keep a
[semantic index](../src/front/module_exports.cpp). It includes ownership,
type and object descriptions, record layout, function signatures,
template heads and constraints. A supported alias pattern also has a
`target`. Parameter indices start at zero. A template application
references the target's name, module, declaration and explicit arguments.
A parameter's optional `default_type` holds a type pattern. An integer
`default_value` can refer to a `value-parameter` by index, hold an
`integer`, or combine operands in a `unary` or `binary` expression.
Operators and operands have independent source locations. A use
records the count of omitted arguments in `defaults`. This keeps default
subtrees on their declarations, including defaults that refer to earlier
parameters.
Declarator layers are stored from the innermost to the outermost,
each with a source location and qualifiers. The
[round-trip test](../tests/modules.py) checks a re-exported generated
record across an alias application, reflection and an ordinary type-id.
It also changes one parameter index and checks for `E.module.image`.
A [second consumer](../tests/conformance/cases/modules/reflect-mixed-import.cpp)
imports a generated type through a re-export, passes a constant requiring
conversion and omits a default in a constrained alias. Import checks
the spellings and the retained operator tree against replay. Rebuild
older interfaces if their saved index lacks these fields.

The producer captures the public
boundary before a private fragment, including re-exports. Import checks
the stored providers and compares the index to the declarations rebuilt
from tokens. Legacy images without the format marker still use token
replay. The index alone cannot reconstruct a module.

## Import-only images

Add `--module-import-only` to `--precompile` or `--module-output` when
the object file will supply the definitions. The C++ engine accepts
`cf::ModuleOutput::ImportOnly` as the third argument to `compile`.
Images with format `cfcpp.import/1` require the semantic export index.
Use `--module-file` or `--module-path` to consume one. Naming it directly
as a translation unit reports `E.module.import_only`.

The image keeps the `module :private;` directive and marks such units
with `private_omitted`. Tokens, locations and imports that occur solely
in the private fragment are omitted, including dependencies reachable
only through those imports. The compiler still checks the complete
source before writing the image. When a complete source unit and an
import-only dependency meet in a compilation, the compiler compares
the importable token sequence and the provider bindings, then retains
the complete definition. Two full replay images still have to agree on
the private fragment too. The [module tests](../tests/modules.py) check
both load orders, missing source files and malformed boundaries.

Treat both formats as source-bearing build artifacts. They include paths
and non-exported declarations needed by importers. Regenerate them when
upgrading across versions. With the default `cfcpp.bmi/1` format a
private implementation edit can invalidate a full replay image even
when the exported interface remains identical. The generated template
rebuild test exercises this distinction.

## Declaration-only interfaces

For a named module containing ordinary free functions,
simple return-expression `constexpr`, `consteval`, and `inline` free or
member functions, namespace variables, simple aggregates, aliases,
unconstrained or simple-constrained alias, class, and variable templates
(including multiple constrained and custom-body destructors, class-scope
`using`-declarations, array-reference/pointer declarators, parameter
pack fold expressions, C++26 pack indexing (`Ts...[I]`, `Ns...[I]`),
placeholder `auto` non-type parameters, and `constexpr auto` variable
templates and static data members),
or simple concepts, use
`--module-semantic-only` with `--precompile` or `--module-output`.
The engine equivalent is `cf::ModuleOutput::Semantic`. The import path
and the requirement to link the provider object are the same as for
`--module-import-only`. Choose one output option per invocation.

~~~sh
printf 'export module api;\nexport int twice(int n){return 2*n;}\n' >api.cppm
printf 'import api;\nint main(){return twice(21);}\n' >use.cpp
cfcpp -c api.cppm -o api.o --module-output=api.cfmi --module-semantic-only
cfcpp -c use.cpp -o use.o --module-file=api.cfmi
cfcpp use.o api.o -o use
~~~

The `cfcpp.semantic/1` image carries a
[declaration table](../src/front/declaration_image.cpp) tagged
`cfcpp.declarations/1`. It contains namespaces, overloads, parameter
names, types, declaration locations and flags, including hidden
declarations needed by implementation units. It has no function bodies
or token stream. Import interns cv-qualified fundamental types, class
types, pointers and references, computes linker names and checks the
resulting export index. A replay image can re-export a semantic
dependency. A semantic provider
can also import or re-export other semantic interfaces. The compiler
restores dependencies first and reuses the provider identity across
a diamond. The graph checks their names and re-export flags against
the declaration table. Imports confined to the private fragment are
omitted and may use either format.

[Namespace variables](../src/front/module_objects.cpp) carry a type,
source location, declared alignment, storage duration and definition
status. An exported declaration such as `extern int queue[];` can gain
its bound from a later definition. A consumer can use the final bound.
An implementation unit can also use non-exported names with
[module linkage](https://timsong-cpp.github.io/cppwp/n5050/basic.link).
The [object tests](../tests/modules.py) delete the sources and link
the provider, implementation and consumer independently as CFIR and
as native objects.

A scalar usable in [constant expressions](https://timsong-cpp.github.io/cppwp/n5050/expr.const.init)
can carry a value. This includes a non-volatile const integer, a
constexpr floating value and a null pointer declared constexpr. A
writable `constinit` object has storage in the provider. Changing only
its initializer can leave the semantic interface unchanged. The
[incremental tests](../tests/incremental.py) also change an exported
constant and check recompilation through a re-export.

A constexpr array or aggregate can carry up to 64 KiB of target data.
The importer checks embedded booleans and null pointers recursively
against the reconstructed layout. [This example](../tests/conformance/cases/modules/object-aggregate.cpp)
uses one imported element as a class template argument and takes
the address of another through two translation units. A mutable field
remains writable at run time and cannot supply a constant value.

[Address entries](../src/front/module_addresses.cpp) bind a constant
pointer or lvalue reference to a named object. A record can hold
several pointers, and one can designate the record itself. The
referent may be a hidden variable or an object in a dependency of
the provider. A hidden name stays outside lookup in the consumer.

The [address example](../tests/conformance/cases/modules/object-addresses.cpp)
imports a pointer to an array element and a pointer to one of its
members. The latter retains the narrower member range. An attempt
to read the next member through that pointer fails constant evaluation,
as does dereferencing a pointer one past the array. A reference can
bind to a mutable object even when its value cannot be read at compile time.

The alias entry contains a target type, declaration location and export
flag. Re-exporting a name preserves the original module's type binding.
[Alias reflection](https://eel.is/c++draft/expr.reflect) can then distinguish
two names denoting the same underlying type. Each occurrence of a provider
in one build must agree on its representation.

Class entries can describe forward declarations, structs, classes and
unions (including anonymous union members and their initializers) with public, protected or private bases (including virtual bases), data members,
static data members, nested records, nested enumerations,
nested type aliases, class-scope `using enum`, friend classes and
friend functions (including friend defaulted `operator==`),
virtual and pure virtual
methods (including `override`, `final`, and defaulted virtual destructors),
defaulted assignment operators, simple return-expression `constexpr`,
`consteval`, and `inline` non-virtual member functions (including `const`
overloads, `static` methods, unambiguous same-class member calls, and
explicit specialization methods), and non-inline member functions.
Ordinary constructors and destructors can live in a separately compiled
provider. Their declaration images preserve parameter defaults, access
and exception specifications. The importing translation unit links to
the provider for construction and cleanup, including unwinding after a
later constructor throws. Non-constexpr inline constructor bodies and
user-written inline destructor bodies still need source replay.

Class [allocation and deallocation operators](../tests/conformance/cases/modules/semantic-storage.cpp)
retain their static signatures, including an implicit non-throwing
exception specification on a deallocator. After restoring parameter types,
the importer checks the storage signatures and selects the deallocation
function for virtual destruction. Tests also cover
[sized array deletion](../tests/conformance/cases/modules/semantic-array-storage.cpp)
and [matching placement cleanup](../tests/conformance/cases/modules/semantic-placement.cpp).
The image distinguishes [`operator co_await`](../tests/conformance/cases/modules/semantic-await-op.cpp)
from a conversion function that returns the same type.

For [in-class definitions](https://timsong-cpp.github.io/cppwp/n5050/dcl.inline)
and [friend definitions](https://timsong-cpp.github.io/cppwp/n5050/class.friend),
implicit inline from the class context applies in the global module.
Inside a named module an ordinary function body can use a translation-unit-local
helper. Explicitly inline and constexpr definitions still undergo the
exposure check. A function defaulted on its first declaration remains inline.
The [ordinary member](../tests/conformance/cases/modules/units/expose_member_fn.cppm)
and [explicit inline member](../tests/conformance/cases/diagnostics/module-exposure-member-fn.cpp)
exercise both sides of the function-body exception in
[basic.link](https://timsong-cpp.github.io/cppwp/n5050/basic.link).

The [importer](../src/front/module_records.cpp)
rebuilds virtual slots, resolves mutually recursive pointers and recomputes
field offsets and implicit special members. The table preserves array bounds, including
a missing outer bound in an alias, and the element qualifiers. Fields
can contain multidimensional arrays of classes and arrays of pointers
to an enclosing class. The [tests](../tests/modules.py) check the
layout on every target. They also import the result of a C++26
`define_aggregate` call through a second aggregate and a re-exported
template, after deleting the original source files. The producer needs
the generator, while downstream code can reflect directly on its result.

An alias template may use plain type parameters, fundamental integral
parameters (including `bool`, signed and unsigned integer types, and
non-dependent integral aliases), earlier aliases, fixed fundamental
types (including multi-token builtin specifiers such as `unsigned long long`,
`signed char`, `short int`, and `long double`) and named classes. Supported declarators include
cv-qualification, pointers, references and arrays.
[Parameter defaults](../tests/modules.py) can refer to earlier parameters.
In a [member template](../tests/conformance/cases/modules/semantic-template-defaults.cpp),
they can also name parameters of the enclosing class. A function template
can deduce a later parameter from the call. A trailing parameter pack can
follow a default even when the pack is empty.

In a [function template](../tests/conformance/cases/modules/semantic-template-packs.cpp)
a template parameter after a pack can have a default or be deduced.
For `template<class... Ts, class U> int f(Ts... xs, U last)`,
`f(42)` leaves `xs` empty and `f<int>(1, 41)` supplies one element.
`f(1, 41)` fails deduction because the non-final function parameter
pack is a [non-deduced context](https://timsong-cpp.github.io/cppwp/n5050/temp.deduct.type).
Separate packs retain their positions in folds, constraints,
`sizeof...` and C++26 pack indexing. The tests cover both direct
imports and re-exports after removing the provider sources.

[Compound patterns](../tests/conformance/cases/modules/semantic-template-expansions.cpp)
include `Pair<A, B>... xs`, nested class and alias applications, and
constant arguments like `Tag<Ns>... ts`. Calls and folds expand the
packs belonging to the innermost ellipsis. Each expansion checks all
lengths before substituting its first element. The reader verifies the
saved pack positions against the uses in each argument or fold.

Array bounds and integer arguments can use those integral parameters,
`sizeof(T)` and `alignof(T)` on type parameters, `sizeof`/`alignof` on
fundamental scalar types, parenthesized and unparenthesized `sizeof` on
expressions, trailing parameter packs and `sizeof...(P)` in alias and class templates,
simple `requires`-clauses representable as `DependentValue` trees,
`true`/`false`, standard integer literals (decimal, octal, hex, binary
with suffixes and digit separators) and built-in arithmetic, bitwise,
comparison, logical, and conditional ternary (`?:`) operators.
For example, a provider can publish both of these declarations.

```cpp
export template<class T, int N> using Row = T[N];
export template<class T, int N, int M = N + 1> using Grid = Row<T, N>[M];
```

An importer can form `Grid<char, 6>` or reflect on its three arguments
without loading the original source. An application contains the original binding and its
explicit arguments. The importer resolves that binding before use
and checks argument positions and declaration order. A hidden
`template<class T> using Ptr = T*;` can supply the target of a public
alias without adding `Ptr` to the consumer's lookup scope.

A class template can use the same parameter, constraint, pack and default forms
(including constrained template parameters `template <Concept T>` and
dependent qualified member types `typename T::member`, nested chains,
`typename Template<T>::member`, and `typename Self::member`).
Simple `constexpr` variable templates (including `inline constexpr`,
dependent types, pointer and array declarators, braced aggregate/array
initializers, packs, defaults, `requires`-clauses, and explicit
specializations for scalar, NTTP, enum, floating-point, and aggregate
values) and simple
concepts whose definitions are representable as `DependentValue` trees
(including `sizeof`, `alignof`, `sizeof...`, NTTP comparisons, `&&`/`||`,
defaults, and `using`-declarations) follow the same representation. The
image stores data members of a `struct`, `class` or `union` in
declaration order (preserving access specifiers, `alignas`, bit-fields,
and `[[no_unique_address]]`), along with concrete, dependent,
template-id, multiple, private and virtual base classes, nested type
aliases, `static constexpr` data members, `static_assert` declarations,
class-scope `using enum`, [member `using`-declarations](../tests/conformance/cases/modules/semantic-template-using.cpp)
for inherited constructors, types, fields, overload sets and individual
enumerators (including enumerators from unrelated classes),
member and hidden-friend defaulted `operator==` and `operator<=>` (auto
and explicit ordering categories), defaulted/deleted
default, copy, and move constructors, defaulted/deleted copy and move
assignment operators and destructors, delegating and empty-body `constexpr`, `consteval`,
and `inline` constructors with member and fixed or dependent
(including template-id) base initializers, injected-class-name
self-references in constructor and method signatures, overloaded member
operators (`operator[]`, `operator()`, C++23 static `operator()`/`operator[]`,
compound assignment, inc/dec, `->`, `<=>`,
arithmetic, bitwise, and comparison), explicit/implicit conversion
operators, method and conversion ref-qualifiers (`&`/`&&`), C++23
explicit object parameters, reference-returning methods and function
templates, bare `this`,
and simple return-expression, `if`/`if constexpr` return,
local `const`/`constexpr`, injected-class-name, reference, and pointer
variable, mutating statement-sequence,
compound assignment, increment/decrement, or `void`-returning
`constexpr`, `consteval`, and `inline` member functions (including
forward-referenced and inherited fields and dependent `this->field`).
Simple return-expression, `if`/`if constexpr` return, local
`const`/`constexpr` variable, mutating statement-sequence, compound
assignment, increment/decrement, and `void`-returning free function
templates retain their written `inline`, `constexpr` and `consteval`
specifiers. Ordinary templates also carry a definition. Their
[specializations](../tests/conformance/cases/modules/semantic-ordinary-address.cpp)
share an address across importers, without becoming usable in
constant expressions. The supported forms include argument deduction,
parameter and template default arguments, simple
`requires`-clauses, trailing `requires`-clauses, trailing parameter
packs, overloads, mixed
non-template overloads, and braced aggregate returns. Partial class
and variable template specializations (with pointer, array-bound,
repeated-parameter, and constrained patterns), and `static_cast`,
functional conversions with parentheses or braces, dependent
`T::member` static constants and enumerators, concept-ids, variable template-ids,
module-local function template calls (deduced and with explicit template
arguments) and overloaded free functions, member access (`.`), arrow
(`->`), subscript (`[]`), postfix member calls, and unary `*`/`&` in
`DependentValue` follow the same representation.
The `dot-destroy` and `arrow-destroy` nodes bind a destructor to a
type parameter or a template-id, and distinguish a matching explicit
qualifier from a virtual call. Substitution reuses ordinary access,
base adjustment, and lifetime checks. A [fold over pointer arguments](../tests/conformance/cases/modules/semantic-dtor-pack.cpp)
records both the function and template parameter packs in receiver-first
order. Separately spelled qualifier and destructor types still require replay.
Each field has its own type pattern and may use an
earlier alias or class template. Explicit class template specializations
(with custom layouts, bases, constructors, methods, defaulted equality,
nested aliases, and class-scope `using enum`) are also preserved. The importer can instantiate the class,
deduce arguments from aggregate initialization and reflect on the result
[after the provider sources have been removed](../tests/modules.py).

Concrete specializations of those primary aggregate class templates can
also appear in exported function signatures, aliases, ordinary aggregate
fields, constexpr objects and subobject addresses, including across
re-exported semantic dependencies. Self-referential pointer wrappers
such as `Ptr<Node>` inside `Node` are completed after template restoration
without forcing a cycle. Non-type template parameters in semantic
interfaces also cover floating-point values (exact IEEE-754 bits),
scoped/unscoped/fixed-base enumerations, `nullptr_t`, pointers to
free functions, pointers and
lvalue references to named global objects, structural aggregate classes
and unions (preserving active variant identity), and non-aggregate
structural classes with `constexpr` constructors and public non-virtual
base classes (including EBO) and out-of-line member functions.

When [ordering overloads after import](../tests/conformance/cases/modules/semantic-argument-values.cpp),
the compiler projects finite floating literals from their stored bits as
hexadecimal significands and binary exponents. The projection retains
integer suffixes, enum types and references to named provider constants.
An integer such as `0xF32` ends in hexadecimal digits. A floating-point
suffix requires a floating-point literal. The standalone tests remove
the provider source before using the image and cover signed zero,
subnormals and [defaults involving earlier arguments](../tests/conformance/cases/modules/semantic-value-mapping.cpp).

Ordinary aggregates and unions can carry pure constant default member
initializers (scalars, bit-fields, arrays and nested non-union aggregates
without relocations or `this` dependence). Non-union aggregates can also
carry runtime default member initializers (scalars, arrays and nested
aggregates) referencing earlier fields, `this->field`, module globals
and unambiguous module functions.

[Class and union templates](../tests/conformance/cases/modules/units/semantic_template_lists.cppm)
can use empty, positional and designated lists for default members,
constructor initializers and `static constexpr` data. Lists can nest
arrays and aggregates, select a union variant and refer to earlier
fields. Comma-separated fields and explicitly typed static data members
retain their own array bounds, pointer layers and initializers.
For grouped declarations such as `static constexpr auto a = N, b{N + 1};`,
the importer checks the deduced types together. The next declaration
starts a new deduction. Both source and imported templates diagnose
`static constexpr auto a = T(N), b = N;` with `E.deduction.declaration`
when `T` is `long` and `N` is an `int`. Clang and GCC 16 accept this
dependent case.

In a [mixed declaration](../tests/conformance/cases/modules/units/semantic_template_placeholders.cppm)
such as `static constexpr const auto *p = P, n{*P};`, each declarator
keeps its own operators. The comparison uses the type deduced for
`auto` before applying those operators. A reference deduced by
`decltype(auto)` keeps the identity of the referred object.

The [lambda tests](../tests/conformance/cases/modules/semantic-template-lambdas.cpp)
exercise default member initializers, returned closures, nested captures,
generic parameters, `noexcept` and conversion to a function pointer.
Instantiation builds the closure from the saved pattern and the current
template arguments. It can run after both the provider and re-exporting
module sources have been removed. A private symbol for a generated call
operator can still belong to an exported inline definition. References
to translation-unit-local entities in the body are checked separately.

The same representation supports variable templates, default
arguments, typed local declarations and returns. The importer preserves
direct-list and copy-list initialization, including the distinction
between `.x{n}` and `.x = {n}` for an explicit constructor. A use that
overrides a default skips substitution of that default. Extracting a
[reflected member](../tests/conformance/cases/modules/reflect-template-members.cpp)
can require its definition even when no ordinary expression uses it.

Inline namespaces, namespace aliases,
namespace-scope `using`-declarations (types, aliases, objects,
enumerators, overload sets, and type templates), `using enum`,
module-local `using`-directives, function types and function pointers
(including `noexcept`, variadic, struct fields, and `nullptr` constants),
`extern "C"` free functions and variables (retaining unmangled C symbol linkage),
[Windows x64 DLL imports](windows.md#dynamic-libraries) of functions,
objects, methods and static members,
`inline` variables and `inline static` data members with constant or
zero initializers,
user-defined literal operators,
deleted functions and methods (including C++26 `= delete("reason")` messages),
conversion operators, pointers to data and function members (including `nullptr` constants),
C++23 explicit object parameters on methods,
member `using`-declarations, inherited constructors,
constexpr string-literal pointers (including `inline constexpr` variables,
aggregates, arrays, nonzero offsets, and wide/UTF character literals),
constexpr function pointers (including overloaded functions,
`inline constexpr` variables, aggregates, and arrays),
defaulted `operator==` and `operator<=>` on classes,
non-empty `constexpr` constructor bodies, unqualified member calls,
cross-module semantic template calls/concepts/constants, and
`while`/`for`/range-`for`/`do-while` loops (with `break`/`continue`),
structured bindings (standalone and in range-`for`), `switch`
statements, C++23 `if consteval`/`if !consteval`, trailing return types,
member and special-member trailing `requires`-clauses, and conditional
`explicit(expr)`/`noexcept(expr)` specifiers in semantic template bodies,
deduced `auto`/`decltype(auto)` return types (preserving parenthesized
expressions), C++20 abbreviated function templates, `decltype(expr)` in
dependent type patterns and concept arguments, constrained placeholder
`auto` NTTPs (`template <Concept auto N>`), `requires`-expressions in
concepts and templates, function parameter packs with folds/`sizeof...(xs)`/
`xs...[I]`, template-template parameters, C++23 `auto(x)`/`auto{x}`
decay-copy, C++26 `= delete("reason")` on class template members and free
function templates, member function templates (static, const, ref-qualified,
constrained, deduced, and variadic packs), nested enums (scoped, unscoped,
and anonymous), nested structs/classes inside semantic class templates,
and default function arguments (constants and expressions referencing
module entities) on free functions and class methods are also supported.

An injected class name in a semantic template denotes the owning
specialization. The reader distinguishes that binding from an application
with [reordered arguments](../tests/conformance/cases/modules/semantic-class-scope-other-reversed.cpp).
It reconstructs the enclosing class when resolving a qualified alias or
a member template default. The exception specification can refer to
[later class members](../tests/conformance/cases/modules/semantic-class-scope-later-equality.cpp)
and to [function parameters](../tests/conformance/cases/modules/semantic-class-scope-parameter-qualified.cpp)
by position. Type patterns with conflicting identities and parameter
indices outside the signature are rejected on import, even for hidden
declarations. Some nested declarators and member bodies still require
source replay.

The [semantic class binding tests](../tests/conformance/cases/modules/semantic-class-binding-interleaved.cpp)
interleave aliases with static constants. The `after_statics` field records
how many preceding static declarations an alias can use. The reader
checks that the counts are nondecreasing and within the record, and
rejects forward references even in a hidden class. A function default
can inspect [an earlier parameter](../tests/conformance/cases/modules/semantic-class-binding-prior.cpp)
or the parameter being declared in an unevaluated operand. Defaults can
also use members declared later in the complete class. The parameter
index and evaluation context are checked before the importer can use
the default. The [image tests](../tests/modules.py) include eleven
mutations of these bindings and ordering fields.

For 73 interfaces at `cd186108`, the consumer was compiled after removal
of the provider source using `--module-semantic-only`. Separate provider
objects or CFIR linked and ran in C++20, C++23 and C++26 at O0 and O2,
with 438 successes per target on the VM and both Windows profiles.
Unqualified access to non-static fields in more complex bodies can still
require declaration replay.

For a [named class or alias template](../tests/conformance/cases/modules/semantic-expand-forward.cpp),
the image stores an `expand` bit on each expanded argument. The reader
reconstructs the [unexpanded packs](https://timsong-cpp.github.io/cppwp/n5050/temp.variadic)
from that argument before resolving the target template. It rejects an
ellipsis on a fixed parameter or a pattern with no unexpanded pack.
A [nested ellipsis](../tests/conformance/cases/modules/semantic-expand-nested.cpp)
forms its own group. Selecting an outer element preserves the full
sequence for the inner expansion. For
[`Values<7, (Ns + 1)..., 9>`](../tests/conformance/cases/modules/semantic-expand-values.cpp)
an empty pack leaves the two fixed arguments in place.

Explicit arguments reaching a trailing pack can outnumber the declared
parameters. An [omitted default](../tests/conformance/cases/modules/semantic-expand-defaulted.cpp)
still belongs to the referenced template. A class or alias parameter
pack uses its own binding scope, even if an outer alias also declares
a pack. In this representation an ellipsis cannot span a fixed slot
and a trailing pack.

An imported [template template parameter](../tests/conformance/cases/modules/units/semantic_ttp.cppm)
can end in a type or integer pack. Each expanded argument records its
own ellipsis. The importer reconstructs its pack bindings from the type
or expression tree and checks the parameter kinds and positions.
For example, `C<(Ns - 1)..., 0, (Ns + 1)...>` gives `C<0>` for an empty
pack and `C<1, 3, 0, 3, 5>` for `2, 4`. Type patterns can contain
qualifiers, pointers, references and nested template-ids such as
`C<Box<Ts>...>`. Nested class template heads can receive a forwarded
template parameter, as in `W<F, T>`. Each inner head has its own
parameter indices. For `template<class X, class Y = X*> class C`,
`C<int>` applies the supplied template with `int, int*`, even when
the supplied template declares a different default for its second
parameter. Integer defaults can also refer to earlier parameters
of the same head. For defaults such as `Y = const Outer*` and
`J = N + I`, the image marks the combined parameter list. Its prefix
contains earlier parameters from each enclosing list in lexical order,
followed by the inner ones. For an inner `I + M + N` inside heads that
introduce `N`, `M` and then `I`, the three indices are 2, 1 and 0.
The reader checks each default against only declarations visible there.
For [template defaults](../tests/conformance/cases/modules/semantic-template-binding.cpp),
the image stores either the provider-relative name of a class template,
alias template or [C++26 concept](../tests/conformance/cases/modules/semantic-concept-default.cpp),
or the position of a matching template parameter. For example, in
`template<template<class> class A, template<class> class B = A>` the
default of `B` refers to position zero. The importer rejects references
to later parameters, ordinary types and templates of the wrong kind.
A [nested alias](../tests/conformance/cases/modules/semantic-template-chain.cpp)
binds its own head before substituting a default such as `U = C<T>`.
This also checks the argument when the alias drops `C` from its result.
The same bindings work for explicit template arguments. In
[`Holder<provider::Slot, T>`](../tests/conformance/cases/modules/semantic-template-application.cpp),
the first argument names a provider template. In `Holder<View, T>`
it names a parameter of the enclosing alias. A
[template template parameter](../tests/conformance/cases/modules/semantic-template-head-name.cpp)
can also take a provider template directly. An imported
[constrained class](../tests/conformance/cases/modules/semantic-concept-application.cpp)
can use a provider or consumer concept passed through an alias. The image
distinguishes concepts from class and alias templates, and checks the
argument against the declared parameter before instantiation.
Some dependent template names and variable template defaults still need replay.

In C++26 a [concept template pack](../tests/conformance/cases/modules/semantic-concept-pack.cpp)
can be the operand of a logical fold or supply arguments to another
concept. The two ellipses have different scopes. In
`(Apply<T, Cs> && ...)` each element replaces `Cs` inside the fold.
In `All<T, Cs...>` the argument list receives the entire pack, including
the empty case. The image marks an expanded argument explicitly and
reconstructs the fold's pack list from its pattern. This distinction
also applies to [compound requirements](../tests/conformance/cases/modules/semantic-concept-pack-requirement.cpp).

An `outer_constraint` flag gives a head constraint access to the same
prefix. The constraint can use all of its own parameters, including
ones bound by default, before the supplied template is applied. The
[nested tests](../tests/conformance/cases/modules/semantic-ttp.cpp)
also distinguish defaults on a receiving template from defaults written
on the forwarding head. Constraints outside the supported expression
grammar still require replay.

A semantic interface can re-export an interface partition of the same
named module. Produce each partition with `--module-semantic-only`,
`--module-output` and `--emit-ir`. Pass the image to the next stage with
`--module-file`. The final image includes all semantic dependencies.
Only that image is needed to compile an importer. Link the objects or
CFIR files from every stage that provides definitions.

In the [partition chain](../tests/conformance/cases/modules/semantic-part-chain.cpp),
two partitions and the primary each provide one default argument.
The first unit owns the function declaration. Later units record its
location, parameter types, previous default count and additions in
`partition_functions`. Loading an update checks the prior declaration
before applying it. A stale signature, duplicate default or conflicting
definition invalidates the image. Completing an imported record or an
extern object also preserves the identity of the original declaration.
[Module tests](../tests/modules.py) remove each provider source and
intermediate image before running the client with separately emitted IR.

Default arguments and member initializers keep a reference to a named
object or to a selected [function overload](../tests/conformance/cases/modules/semantic-part-over-ptr.cpp).
An address constant has a symbol and an offset. Saving the offset alone
would turn `&object` into a null pointer. The importer resolves the
binding before applying decay, base conversions and reference binding.
A [temporary aggregate](../tests/conformance/cases/modules/semantic-part-const-agg.cpp)
is materialized for each call. A string literal carries its character
type and complete bytes, including embedded zeros and the terminator.
Loading checks overload indices, type compatibility, character width
and termination. The module tests also call an inherited conversion to
a function pointer from an independently compiled client.

An [exported using-declaration](../tests/conformance/cases/modules/semantic-part-using-mix.cpp)
can introduce an overload set assembled from a partition and local
declarations. The importer keeps the set visible **at the declaration**.
A later overload in the target namespace does not join that set. A
partition function is identified by its original declaration location
and an occurrence number for declarations sharing a location, such as
[macro expansions](../tests/conformance/cases/modules/semantic-part-using-macros.cpp).
An intervening definition can replace the function body. It cannot
change where the declaration was introduced. The loader resolves this
identity in the imported scope and checks declaration order there.
Producer and consumer lookup epochs have separate numbering.

The same visibility checks apply to a partition enum named by
`using enum`. Exporting a using-declaration cannot expose a hidden
module-linkage function, object or class. The test suite keeps the
negative cases even when a reference compiler accepts them.

A provider with an unsupported declaration or dependency reports
`E.module.semantic`. Use the replay formats for declarators, bodies,
initializers and constraints outside the supported pattern grammar,
including expansion of base specifiers, inline variables
without a supported constant value, objects with internal linkage, rvalue references,
constants containing volatile fields, addresses of temporaries,
header units and implementation partitions. A partition dependency
requiring token replay also prevents the use of semantic-only output.
A semantic image is a build artifact. It can disclose paths and names.
Regenerate it with the producer and treat it as trusted input.

Select a provider in the [incremental builder](#incremental-native-build)
with `--semantic-module api`. The option is repeatable. A function body
edit that preserves the table and export index only rebuilds that
provider and relinks. A changed signature, field, name or recorded location
can also invalidate importers. The [incremental tests](../tests/incremental.py)
cover both edits through a re-export, switching modes and a failed update.
Changing a hidden alias default can also change an instantiation in
another module. The builder tracks that dependency even if the export
index is unchanged.

### Character literals

The [character literal tests](../tests/conformance/cases/modules/semantic-character-types.cpp)
check overload selection for `char`, `wchar_t`, `char8_t`, `char16_t` and
`char32_t`. The provider uses the target's literal decoder and stores
the resulting type and value in a character node. The importer keeps
that node distinct from an integer literal, including for a
[multicharacter literal of type `int`](../tests/conformance/cases/diagnostics/character-null-multi.cpp).
Only integer literal zero can supply the integral form of a null pointer
constant. A suffix that requires literal operator lookup still needs
token replay.

### Block declarations in function templates

A declaration image records the [type pattern](../tests/conformance/cases/modules/semantic-block-types.cpp)
of each supported local declaration. Instantiation checks an alias even
when no later declaration uses it. An alias in a discarded branch stays
uninstantiated. A local can refer to an earlier declaration through
[`decltype`](../tests/conformance/cases/modules/semantic-block-decl.cpp).
Default initialization, direct initialization with a possibly empty
argument pack and list initialization retain their separate rules.

An alias receives a position in the enclosing block. A
[nested lambda](../tests/conformance/cases/modules/semantic-block-lambda.cpp)
uses the type formed there, even if its call operator takes a different
parameter at the same position. Its own template parameters can hide
outer aliases. [Loop declarations](../tests/conformance/cases/modules/semantic-block-range.cpp)
use the same substitution path. Unsupported declarators still require
token replay.

### Functional conversions

The declaration image carries the [conversion target](../tests/conformance/cases/modules/semantic-construct-target.cpp)
as a scalar, a parameter position or a bound type pattern. It preserves
the [initializer clauses](../tests/conformance/cases/modules/semantic-construct-list.cpp)
and distinguishes direct-list-initialization from a parenthesized
argument list. A single parenthesized expression keeps the original
one-operand encoding. Empty and multi-argument forms, including an
[argument expansion](../tests/conformance/cases/modules/semantic-construct-args.cpp),
carry a sequence. Both parsers call the same conversion routine after
substitution, when the target and the argument count are known.

The [module tests](../tests/modules.py) also check deleted constructors,
empty reference initialization, excess arguments and narrowing with no
provider source available. Unrepresented declarators and expressions
still require token replay.

### Variable template applications

A [variable template-id](../tests/conformance/cases/modules/semantic-value-id.cpp)
in an exported definition records a reference to the provider declaration
and a list of type, value or template arguments. The importer checks the
declaration kind, parameter positions and arity. Substitution expands
[packs](../tests/conformance/cases/modules/semantic-value-expansion.cpp)
and uses the usual default argument, specialization selection and variable
instantiation paths. A use can appear in a constant initializer, a
function body, a class member or a [constraint](../tests/conformance/cases/modules/semantic-value-predicate.cpp).

[Qualified names and namespace aliases](../tests/conformance/cases/modules/semantic-value-visibility.cpp)
bind in the defining scope. An importer can instantiate the exported
function while the underlying variable template remains hidden. The
[re-export fixture](../tests/conformance/cases/modules/semantic-value-bridge.cpp)
uses a second semantic interface. The tests remove the provider sources
before compiling the client. Other dependent forms still need replay,
including variable templates supplied through template parameters.

### Ordering imported constraints

The [semantic concept fixture](../tests/conformance/cases/modules/semantic-concept-id.cpp)
overloads functions on both leading and trailing requires-clauses. The
importer uses the bound expression for satisfaction and reconstructs
the constraint spelling used by template identity and partial ordering.
This keeps overloads with identical parameter types in distinct
specialization cache entries. A named refinement wins in either
declaration order. Two separately defined concepts with identical
bodies still produce distinct atomic constraints.

A member type alias binds its type at the point of declaration.
Later [aliases](../tests/conformance/cases/modules/semantic-member-map-chain-argument.cpp),
[fields](../tests/conformance/cases/modules/semantic-member-type-pointer-list.cpp),
[member template defaults](../tests/conformance/cases/modules/semantic-member-type-default-type.cpp)
and constraints can reuse that type. Each declarator adds its own
layers to the shared specifiers, including in a [class typedef](../tests/conformance/cases/modules/semantic-member-type-typedef.cpp).
The importer checks parameter positions in both the alias and its uses.
A [requirement parameter](../tests/conformance/cases/modules/semantic-member-type-requirement-parameter.cpp)
can hide an alias with the same name. More complex declarators such as
typedefs for function pointers can still require source replay.

An imported member compares the [positions of enclosing parameters](../tests/conformance/cases/diagnostics/module-outer-positions.cpp)
even if two arguments of the class have the same type. A class
[concept parameter](../tests/conformance/cases/diagnostics/module-enclosing-forward.cpp)
stays dependent when forwarded to a named concept. The argument
supplied to the class determines [satisfaction](../tests/conformance/cases/modules/semantic-enclosing-viability.cpp).
It does not participate in subsumption. A [global concept](../tests/conformance/cases/modules/semantic-enclosing-global.cpp)
retains its qualified name when the member has an enclosing parameter
with the same spelling.

An [empty concept-id](../tests/conformance/cases/modules/semantic-query-chain.cpp)
keeps its empty argument list. The reader checks the omitted arguments
against the referenced head, including defaults that depend on earlier
arguments. For an [imported alias](../tests/conformance/cases/modules/semantic-mapped-alias.cpp),
ordering reconstructs the operands of its value arguments from the
bound expressions. This includes [scalar alignment queries](../tests/conformance/cases/modules/semantic-query-alignment.cpp)
and preserves the type of a [deduced constant](../tests/conformance/cases/diagnostics/module-query-deduced.cpp).

An argument of a [concept-id](../tests/conformance/cases/modules/semantic-apply-array.cpp)
can expand into the trailing pack of a named concept or a
[concept template parameter](../tests/conformance/cases/modules/semantic-apply-head-prefix.cpp).
The argument owns its ellipsis. In `Box<Ts, Ts...>...`, for example,
the [outer expansion](../tests/conformance/cases/modules/semantic-apply-nested.cpp)
uses the first `Ts`, while the second contributes the full pack to
each specialization. Substitution also preserves the sequence used
to [compare atomic mappings](../tests/conformance/cases/modules/semantic-order-pack-mixed.cpp).

For a compound requirement the first argument is `decltype((E))`.
A [constant pack](../tests/conformance/cases/modules/semantic-apply-result-local.cpp)
can refer to a local parameter of the requires-expression. An
[empty expansion](../tests/conformance/cases/modules/semantic-apply-result-no-values.cpp)
leaves just the implicit argument. The importer checks the type
concept's first parameter and the position of every expansion before
instantiation. Expansions that would cross a fixed parameter still
require source replay.

The [type argument fixture](../tests/conformance/cases/modules/semantic-concept-types.cpp)
also exercises type arguments in concept-ids, compound requirements and
explicit function template calls. These share the representation used
for local parameter types, including a dependent member path, optional
`const` and a pointer or reference layer. The image reader checks the
parameter position and indirection kind. Invalid substitutions, including
forming a pointer to a reference, can make the constraint unsatisfied.
The representation does not yet cover arbitrary declarators here.

For a [class or alias template-id](../tests/conformance/cases/modules/semantic-concept-class-id.cpp)
the image stores a declaration type pattern. A named template keeps
its [provider identity](../tests/conformance/cases/modules/semantic-concept-identity.cpp)
and a [template parameter](../tests/conformance/cases/modules/semantic-concept-template-id.cpp)
keeps its index. The importer binds these references before substituting
the arguments. This also applies to [return-type constraints](../tests/conformance/cases/modules/semantic-concept-return-class.cpp)
and [explicit arguments on a call](../tests/conformance/cases/modules/semantic-call-class-id.cpp).
Reconstructing the type from that binding preserves the head's defaults
when ordering constrained overloads.

The same representation carries type operands of `sizeof`, `alignof` and
[type requirements](../tests/conformance/cases/modules/semantic-template-requirement.cpp).
[Local parameters](../tests/conformance/cases/modules/semantic-local-nested.cpp)
of a requires-expression can use a nested template-id. Substitution
forms each type before checking the body, including the adjustment of
[array or function parameters](../tests/conformance/cases/modules/semantic-local-parameter.cpp)
to pointers. Naming a class specialization does not require its completion. A
[size query](../tests/conformance/cases/modules/semantic-template-member.cpp)
does require a complete object type after substitution. An invalid alias
can make a requirement false. [Declarators](../tests/conformance/cases/modules/semantic-type-query.cpp)
preserve references, pointers, cv-qualification and dependent array
bounds. A [static data member](../tests/conformance/cases/modules/semantic-type-value.cpp)
remains an expression operand of `sizeof`.

For a dependent qualified-id such as `Box<T>::n`, the `type-member`
node holds the member name and one qualifier. A simple `T::n` uses
the parameter index. A [class or alias application](../tests/conformance/cases/modules/semantic-qualified-alias.cpp),
[nested type path](../tests/conformance/cases/modules/semantic-qualified-nested.cpp)
or [C++26 indexed type](../tests/conformance/cases/modules/semantic-qualified-directindex.cpp)
uses a type pattern. The template name retains its
[provider binding](../tests/conformance/cases/modules/semantic-qualified-shadow.cpp).
The importer forms the class, checks access and looks up the member.
An unparenthesized address can form a [member pointer](../tests/conformance/cases/modules/semantic-qualified-member.cpp).
The image reader verifies the pack positions from the type in an enclosing
[fold](../tests/conformance/cases/modules/semantic-qualified-pack.cpp)
or [call expansion](../tests/conformance/cases/modules/semantic-qualified-arg.cpp).

An unqualified free `call` records its ordinary provider binding and
`unqualified`. At instantiation the importer can add candidates by
[argument-dependent lookup](../tests/conformance/cases/modules/semantic-lookup-friend.cpp).
[Qualified calls](../tests/conformance/cases/modules/semantic-lookup-qualified.cpp)
use only the recorded binding. Namespace functions and templates share
a dense `order` within each interface. A template first declared before
a [later definition](../tests/conformance/cases/modules/semantic-lookup-definition.cpp)
can carry a distinct `definition_order`. The reader validates these
positions and maps them into the importer's declaration index. This
preserves the ordinary overloads visible at the definition even when
[another template](../tests/conformance/cases/modules/semantic-lookup-late-template.cpp)
is declared later. A call with no ordinary binding records `adl_only`.
It can find a [hidden friend](../tests/conformance/cases/modules/semantic-adl-friend.cpp)
or an [explicit template-id](../tests/conformance/cases/modules/semantic-adl-value.cpp)
at instantiation. An unrelated overload in the importer stays out of scope.

A namespace `using` declaration records an `entity` and an introduction
`order` for each selected function or template. Later overloads stay
outside that set until a [second using-declaration](../tests/conformance/cases/modules/semantic-using-repeated.cpp)
introduces them. This applies to [exported names](../tests/conformance/cases/modules/semantic-using-plain.cpp)
and [chains of declarations](../tests/conformance/cases/modules/semantic-using-earlynested.cpp).
If a call finds several overload sets, `lookup_paths` retains all
contributing namespaces. The importer checks the spelling of every
path, then merges candidates by declaration identity. This includes
[transitive nominations](../tests/conformance/cases/modules/semantic-nominate-nested.cpp),
[cycles](../tests/conformance/cases/modules/semantic-nominate-cycle.cpp),
[alias qualifiers](../tests/conformance/cases/modules/semantic-nominate-alias.cpp)
and [inline namespaces](../tests/conformance/cases/modules/semantic-nominate-inline.cpp).
A [qualified call](../tests/conformance/cases/modules/semantic-nominate-qualno.cpp)
still suppresses ADL. Bindings outside the provider can require replay.

Exporting a `using` declaration checks the linkage of each target
at its point of introduction. A [type alias](../tests/conformance/cases/modules/semantic-link-chaina.cpp)
can name a class with module linkage. Every function in an
[overload set](../tests/conformance/cases/diagnostics/module-using-overload.cpp)
must have external linkage. A declaration inside a linkage specification
can belong to the global module. The optional `global_module` table
stores names for objects and types and declaration positions for
individual overloads. The reader verifies both lists and checks the
exported bindings again. The [provider](../tests/conformance/cases/modules/units/semantic_link_external.cppm)
can expose `api::add` while keeping `detail::add` out of importer lookup.
See [export declarations](https://timsong-cpp.github.io/cppwp/n5050/module.interface#5)
and [module attachment](https://timsong-cpp.github.io/cppwp/n5050/module.unit).
The lookup prefix identifies the provider even when the declaration
belongs to the global module. Link names for such entities use the
ordinary namespace path, including in parameter types and the scope
of out-of-line member definitions. A [plain caller](../tests/conformance/cases/modules/global-link-bridge.cpp)
and [provider](../tests/conformance/cases/modules/units/global_link_bridge.cppm)
can call each other without an import. The reader reconstructs linker
names using the original attachment of each overload.

For [corresponding declarations](https://timsong-cpp.github.io/cppwp/n5050/basic.scope.scope#4)
in the same target namespace, the parser checks [module attachment](https://timsong-cpp.github.io/cppwp/n5050/basic.link#10)
before merging declarations. An importer can complete an
[extern array](../tests/conformance/cases/modules/attach-cross-objarray.cpp)
or a [class](../tests/conformance/cases/modules/attach-cross-recordext.cpp)
belonging to the global module. Defining a [named module's function](../tests/conformance/cases/diagnostics/module-attach-import-func.cpp)
in the global module is ill-formed. A distinct [parameter pattern](../tests/conformance/cases/modules/attach-cross-fptr.cpp),
[return type of a function template](../tests/conformance/cases/modules/attach-cross-fdiffr.cpp)
or [constraint](../tests/conformance/cases/modules/attach-cross-fdiff.cpp)
can identify a separate overload. The [import tests](../tests/modules.py)
compare diagnostics from source and from declaration images, including
re-exports.

A [global module fragment](https://timsong-cpp.github.io/cppwp/n5050/module.global.frag)
can include a header declaring a function, object, tag or template.
A corresponding declaration in the named module's purview must still
agree on attachment. For instance, after a header declares `int f(int);`,
the module can define `int f(long);` but cannot redeclare `int f(int);`
outside a linkage specification. In the [header tests](../tests/modules.py)
the importer sees the exported overload and can introduce its own.
The parser records which files introduce each overload so that the
other declarations from the private header stay hidden. Forward
declarations of variable templates still need source replay. Merging
declarations across independent providers and out-of-class definitions
needs more work.

A namespace extension in the module and its declaration in a visible
header participate in the same qualified and unqualified lookup.
[Using-declarations](../tests/conformance/cases/modules/module-fragment-api.cpp)
can export individual header bindings. The provider can call an
[overload](../tests/conformance/cases/modules/module-fragment-overload.cpp)
that is hidden from the importer. In this example the provider chooses
two exact matches and computes 41. The importer can only call the
exported overload, which adds 1. The replay test removes both the
original header and interface before compiling its consumer.

The ten namespace examples passed 171 checks across the VM and both
Windows x64 targets at the applicable optimization levels. In the cl
comparison the overload case returned 61 in all three editions. Clang
19 and GCC 14 returned 42 for the C++20 case. These checks cover
replayed and import-only interfaces. Independently serializing all
global fragment declarations for a semantic image remains open.

When both declarations belong to the global module, the lookup prefix
can differ between the importer and the provider. The first declaration
supplies the key for [existing specializations](../tests/conformance/cases/modules/attach-global-several.cpp).
A later definition supplies its own [lookup context](../tests/conformance/cases/modules/attach-global-lookup.cpp).
The same rule keeps an [early call](../tests/conformance/cases/modules/attach-global-early-call.cpp)
bound to the eventual function body. The importer can also add a
[partial specialization](../tests/conformance/cases/modules/attach-global-partial.cpp)
or [another overload](../tests/conformance/cases/modules/attach-global-overload.cpp).

[Inheriting C language linkage](https://timsong-cpp.github.io/cppwp/n5050/dcl.link)
does not move a definition to another module. In a named interface
the [definition of `c_mul`](../tests/conformance/cases/modules/units/semantic_c_link.cppm)
repeats the linkage specification. A [bare definition](../tests/conformance/cases/diagnostics/module-c-definition-attachment.cpp)
there would change attachment. GCC 14 and Clang 19 both diagnose
that definition. A [global module importer](../tests/conformance/cases/modules/semantic-c-callback.cpp)
can define the function without repeating `extern "C"` and call it from
the provider.

A C++26 importer retains the distinction between a declaration and
[a using-declarator](../tests/conformance/cases/diagnostics/reflect-import-func.cpp).
A nested type binding carries `from_using` when introduced from a base
class. Re-exporting an import preserves this information. An
[explicit template-id](../tests/conformance/cases/modules/semantic-attachment-function.cpp)
can still name a specialization through that binding.

A provider can [instantiate an exported function template](../tests/conformance/cases/modules/units/semantic_instantiated_same.cppm)
implicitly or with an explicit instantiation definition. The object or IR
retains the generated body. The declaration image stores the primary
once and preserves [ordinary overloads](../tests/conformance/cases/modules/semantic-instantiated-overload.cpp)
separately. After source removal, the importer can deduce different
arguments and [compare function addresses](../tests/conformance/cases/modules/semantic-instantiated-addr.cpp)
across the link. This follows the [explicit instantiation rules](https://timsong-cpp.github.io/cppwp/n5050/temp.explicit#5).
An explicit specialization can have a different body and an explicit
instantiation declaration can suppress emission. These cases still
require replay.

In an ordinary inline body the provider has already
[resolved each call](https://timsong-cpp.github.io/cppwp/n5050/temp.over).
For an overloaded name the call carries a one-based declaration index
within its owning namespace and name. A `template_args` list selects
the template declarations, even for [an empty pack](../tests/conformance/cases/modules/semantic-selected-empty.cpp).
The importer reconstructs the specialization from its primary and
concrete arguments. Later [ordinary overloads](../tests/conformance/cases/modules/semantic-selected-later.cpp),
[more constrained templates](../tests/conformance/cases/modules/semantic-selected-constraint.cpp)
and [client declarations](../tests/conformance/cases/modules/semantic-selected-client.cpp)
cannot redirect the call. The importer also checks the index, argument
count and type or value category.

This representation covers supported scalar-returning calls to
namespace-scope functions in the same provider. Template arguments can
include [qualified types](../tests/conformance/cases/modules/semantic-selected-pointer.cpp),
[record specializations](../tests/conformance/cases/modules/semantic-selected-class-type.cpp),
folded scalar values and a trailing pack. Calls in default arguments,
member initializers and [constexpr constructors](../tests/conformance/cases/modules/semantic-selected-ctor-nested.cpp)
use the same representation. A constructor that refers to a namespace
entity waits for declarations and objects in the image. Other constructors
remain available during type completion. Template template arguments and
non-final packs in these resolved calls still require replay.

cfcpp applies the [CWG 2443 resolution](https://cplusplus.github.io/CWG/issues/2443.html)
in all three modes. The [grammar](https://timsong-cpp.github.io/cppwp/n5050/dcl.pre#1)
requires a *name-declaration* immediately after `export` or a language
linkage string. An explicit instantiation is a *special-declaration*.
It can appear in a [braced declaration sequence](../tests/conformance/cases/modules/units/semantic_export_scope_block.cppm)
or [exported namespace](../tests/conformance/cases/modules/units/semantic_export_scope_ns.cppm).
GCC 14 and Clang 19 accepted the five direct forms in the C++20 probes,
including [this unbraced declaration](../tests/conformance/cases/diagnostics/module-direct-instantiation-link.cpp).
MSVC 19.52 diagnosed all five forms at their declaration lines in all
three modes. It also rejected an [instantiation in a braced linkage specification](../tests/conformance/cases/modules/units/semantic_instantiated_cxx.cppm)
with C7760. GCC 14 and Clang 19 accepted that case in C++20.

A qualified definition of a [static data member](../tests/conformance/cases/modules/units/native_link_named.cppm)
in an exported namespace updates the class member. It creates no
additional variable binding in the namespace. The enclosing export
context still needs interoperability checks. GCC 14 accepted the
[export block](../tests/conformance/cases/modules/units/semantic_export_scope_data.cppm)
and [linkage block](../tests/conformance/cases/modules/units/semantic_export_scope_link.cppm)
cases in C++20, while Clang 19 rejected those two definitions.

A declaration and its definition share a function pattern after merging
[default arguments](../tests/conformance/cases/modules/semantic-parameter-renamed.cpp).
A lone `void` denotes an empty parameter list. Substitution adjusts
[array](../tests/conformance/cases/modules/semantic-parameter-matrix.cpp)
and [function](../tests/conformance/cases/modules/semantic-parameter-function-type.cpp)
parameters to pointers, preserving inner bounds and
[references to arrays](../tests/conformance/cases/modules/semantic-parameter-array-reference.cpp).

For calls such as `x.template read<T, N>()` the `dot-call` and
`arrow-call` nodes preserve the receiver and an optional `template_args`
array. A present but empty array excludes non-template overloads for
[member](../tests/conformance/cases/modules/semantic-memberid-empty.cpp)
and [free calls](../tests/conformance/cases/modules/semantic-memberid-freeempty.cpp).
[Nested types](../tests/conformance/cases/modules/semantic-memberid-nested.cpp)
keep their provider binding. The importer substitutes each argument
and uses ordinary member lookup, overload resolution, access checks
and receiver evaluation. Failure to form a member template-id in a
[dependent requirement](../tests/conformance/cases/modules/semantic-memberid-requirement.cpp)
makes the requirement false. Member variable template-ids and arbitrary
conversion-function-ids can still require replay.

After `.` or `->`, the image represents a qualified name by an array
of 2 to 32 identifiers in `name` or `callee`. A single identifier
keeps its string spelling. On substitution, lookup starts in the
receiver's class and checks access to each qualifier before looking
up the final member. A [qualified base call](../tests/conformance/cases/modules/semantic-path-virtual.cpp)
bypasses a virtual override. A [member template](../tests/conformance/cases/modules/semantic-path-member-template.cpp)
can have explicit arguments on the final component. The component
array cannot encode template arguments on intermediate qualifiers.

For template functions, methods and lambdas, a plain `auto` or
`decltype(auto)` return keeps the `deduced_result` shorthand. A
placeholder with qualifiers or declarator layers uses the structured
`result` pattern instead. The importer applies deduction to the
returned expression, including [pointer reference binding](../tests/conformance/cases/modules/semantic-result-slot.cpp)
and [reference collapsing in a generic lambda](../tests/conformance/cases/modules/semantic-result-lambda-generic.cpp).
The loader rejects conflicting forms, malformed layers and a qualified
`decltype(auto)`.

In an explicit argument list each `pack-expansion` wraps one `pattern`.
When loading the image, the reader reconstructs the pack references
within that pattern and rejects an expansion with none. A
[second use](../tests/conformance/cases/modules/semantic-call-pack-repeat.cpp)
of a pack starts again at the first element. A nested ellipsis owns
its uses, so [a fold](../tests/conformance/cases/modules/semantic-call-pack-outer-mixed.cpp)
can select a single type and still pass the entire pack in the same
call. Packs expanded [together](../tests/conformance/cases/modules/semantic-call-pack-zip.cpp)
must have equal lengths. The same substitution rules apply to
[free calls](../tests/conformance/cases/modules/semantic-call-pack-free-sizes.cpp),
[member calls](../tests/conformance/cases/modules/semantic-call-pack-size-count.cpp)
and [requirements](../tests/conformance/cases/modules/semantic-call-pack-requirement.cpp).
A zero-length expansion preserves the explicit `<>` and
[skips substitution of its pattern](../tests/conformance/cases/modules/semantic-call-pack-no-member.cpp).

A [dependent bound](../tests/conformance/cases/modules/semantic-form-pack-offset.cpp)
can be the only occurrence of a pack in a type argument. The reader
also records uses inside `decltype` and preserves the distinction between
[a declared reference](../tests/conformance/cases/modules/semantic-form-pack-forwarding.cpp)
and [an expression naming it](../tests/conformance/cases/modules/semantic-form-pack-forwarding-lvalue.cpp).
The operand stays unevaluated, so a
[called function](../tests/conformance/cases/modules/semantic-form-pack-call-xvalue.cpp)
can lack a definition. Lookup, substitution and access checking still apply.

Type and expression substitution share the visible argument slots.
In `decltype(u)[sizeof(u)]...`, the [element and bound](../tests/conformance/cases/modules/semantic-decltype-boundcall.cpp)
see the same function argument. An argument such as
[`Seq<decltype(u), Seq<decltype(u)...>>...`](../tests/conformance/cases/modules/semantic-decltype-combine.cpp)
selects one element for the outer use while the inner list still sees
the whole pack. A [requirement-local object](../tests/conformance/cases/modules/semantic-decltype-local-bound.cpp)
remains in scope through the type-id. The reader checks each function
slot against the surrounding parameter list and associates each pack
use with the innermost ellipsis. An out-of-range slot, an unexpanded
pack or an ellipsis left without a pack makes the image invalid.

For a [dependent cast](../tests/conformance/cases/modules/semantic-cast-eval-move.cpp)
the image identifies the target by one of a scalar name, enumeration,
parameter index or type pattern. The reader visits the target before
the operand. In `static_cast<U&&>(u)...`, this records the type pack
and then the function pack, even when their indices in their respective
parameter lists are equal. A [target alone](../tests/conformance/cases/modules/semantic-cast-eval-castonly.cpp)
can determine a fold's width. Substitution uses the same cast and
reference-binding rules for [evaluated arguments](../tests/conformance/cases/modules/semantic-cast-eval-forward.cpp)
and [unevaluated operands](../tests/conformance/cases/modules/semantic-cast-type-decl.cpp).

A [function template declaration](../tests/conformance/cases/modules/units/semantic_fwd_multiple.cppm)
sets `declaration_only` in the image's function entry. It carries a
signature without a return expression. The reader rejects a body or
a deletion flag on that declaration. An importer can take the
[address of a specialization](../tests/conformance/cases/modules/semantic-fwd-address.cpp)
or request several specializations before supplying their definition.
A [use in sizeof](../tests/conformance/cases/modules/semantic-fwd-unevaluated.cpp)
can require only the declared return type.

The declaration stores [default arguments](../tests/conformance/cases/modules/semantic-fwd-dependent-default.cpp),
[constraints](../tests/conformance/cases/modules/semantic-fwd-combined.cpp)
and the [exception condition](../tests/conformance/cases/modules/semantic-fwd-parameter-exception.cpp)
as expressions with positional references to parameters. The importer
compares these predicates with the corresponding expressions in the
definition, accounting for grouping added by the reader. Changing the
[exception specification](../tests/conformance/cases/diagnostics/module-fwd-condition-change.cpp)
remains an error. The [module tests](../tests/modules.py) compare
diagnostics after deleting the provider source.

A [forward declaration](../tests/conformance/cases/modules/semantic-template-incomplete.cpp)
of a class template stores its class-key in `forward` and omits the
definition. This keeps a [pointer alias](../tests/conformance/cases/modules/semantic-opaque.cpp)
usable while the specialization remains incomplete. The importer checks
the constraints before forming the type and selects specializations
before attempting completion. An [incomplete partial specialization](../tests/conformance/cases/modules/semantic-forward-partial.cpp)
can therefore prevent use of an otherwise complete primary. Only class
template heads and partial arguments supported by the declaration table
use this path. Other forms still require replay.

In C++26 a [concept template parameter](../tests/conformance/cases/modules/semantic-concept-argument.cpp)
has its own parameter head in a declaration-only image. A reference
to this parameter records its position. A named concept supplied by
the provider records its module-relative name. This distinction lets
the importer forward a local concept and preserves shadowing when a
parameter has the same name as a provider declaration.
[Defaults in the head](../tests/conformance/cases/modules/semantic-concept-head.cpp)
are bound before applying the supplied concept, including defaults that
refer to an enclosing integer parameter. [Compound requirements](../tests/conformance/cases/modules/semantic-concept-result.cpp)
use the same representation for their return-type constraints.
The decoder checks the dialect, kind and parameter index and rejects a
reference with both an index and a name. For [an empty argument list](../tests/conformance/cases/modules/semantic-empty-head-distinct.cpp)
the default comes from the parameter's head, even when the supplied
concept declares another default. A [trailing pack](../tests/conformance/cases/modules/semantic-empty-head-types.cpp)
can receive no arguments.

For a [dependent constant parameter](../tests/conformance/cases/modules/semantic-value-parameter.cpp)
such as `template<class T, T V>`, the declaration table records the index of
`T`, the [member type path](../tests/conformance/cases/modules/semantic-value-member.cpp)
if present, and the cv-qualifiers and pointer or reference operators.
An inner template parameter can also [refer to an enclosing type](../tests/conformance/cases/modules/semantic-value-deep.cpp).
Its type and default each identify the head in which their indices are
interpreted. During import the compiler binds the earlier parameters,
forms the declared type, and converts the constant. This also applies to
[template arguments in aliases](../tests/conformance/cases/modules/semantic-value-application.cpp)
and [previously formed specializations](../tests/conformance/cases/modules/semantic-bound-specialization.cpp).
This representation does not cover arbitrary dependent declarators.

Concrete specializations with a [deduced constant argument](../tests/conformance/cases/modules/semantic-deduced-type.cpp)
carry the type of the argument after deduction. A scalar or enumeration
already identifies its own type. A [pointer](../tests/conformance/cases/modules/semantic-deduced-pointer.cpp),
[function address](../tests/conformance/cases/modules/semantic-deduced-function.cpp)
or [structural object](../tests/conformance/cases/modules/semantic-deduced-object.cpp)
uses the same type description as a declaration. The importer checks this
description against the argument kind and resolves named objects and
functions in the provider's scope. This supports independent compilation
of aliases and explicit specializations of a `template<auto N>` class.
Concrete specializations with a pack or a template template parameter
still need replay.

When deducing a type such as `Width<T>`, the matcher checks the
[omitted constant arguments](../tests/conformance/cases/modules/semantic-deduce-default.cpp)
against the provider's stored defaults. It substitutes the earlier
bindings in order and converts each result to the declared parameter
type. This distinguishes an `auto` default of `42u` from an explicitly
supplied `42`, as well as positive and negative floating-point zero.
The [reference test](../tests/conformance/cases/templates/deduce-default-reference.cpp)
compares the identity of the referred-to object in source templates.

The [provider](../tests/conformance/cases/modules/units/semantic_concept_id.cppm)
also constrains a template template parameter. The parameter's lexical
scope supplies the module during parsing, before it has an entity name.
Matching checks subsumption before applying the argument. The
[negative case](../tests/conformance/cases/modules/template-argument-constraint.cpp)
rejects a stricter argument even though the concrete type would satisfy
both constraints. Nested mappings across several re-exports and arbitrary
dependent expressions need more coverage.

## Internal linkage across module units

An [implementation unit](../tests/conformance/cases/modules/units/local_impl.cppu)
can use a module-linkage helper from the primary interface. Its own
`static` function and object can have the same names as those in that
[interface](../tests/conformance/cases/modules/units/local_source.cppm).
An import does not introduce the provider's internal names into a second
translation unit. See [declaration precedence](https://timsong-cpp.github.io/cppwp/n5050/basic.lookup.general)
and [linkage](https://timsong-cpp.github.io/cppwp/n5050/basic.link).

The [import step](../src/front/module_local.cpp) ends the affected
bindings after processing the provider. A mixed overload set retains
the other candidates. Entities already bound in the provider stay alive
for constant evaluation. Its [dynamic initialization](../tests/conformance/cases/modules/unit-local-init.cpp)
runs with the defining unit. At a permitted non-odr-use in a template,
a [provider constant](../tests/conformance/cases/modules/module-exposure-bindings.cpp)
can be read by value even after a different declaration with the same
name appears in the consumer. The binding belongs to that template.
An implementation unit cannot look up the provider's internal object.

The lexical check respects [condition, loop and structured binding scopes](../tests/conformance/cases/modules/exposure-control-shadow.cpp).
It still diagnoses exposure [after the selection](../tests/conformance/cases/diagnostics/module-exposure-control-end.cpp),
in a [range initializer](../tests/conformance/cases/diagnostics/module-exposure-range-initializer.cpp)
or through [explicit global qualification](../tests/conformance/cases/diagnostics/module-exposure-control-global.cpp).

The interface check walks explicit arguments in nested type patterns
without instantiating the enclosing template. It also checks default
arguments, head constraints and simple lexical bindings in inline
template bodies. An address can expose a constant even when its value
alone is usable. The [lexical scan](../src/front/lexical.hpp) distinguishes
block, lambda and requirement parameters. Complex declarators, mixed
overload sets and expressions whose odr-use depends on substitution
still need additional checks.

## Header visibility

A text header can contribute different declarations on consecutive
inclusions. For example, a map and a set can include the same container
implementation with different definitions of the class name. The
preprocessor keeps each expansion separate. The [replay image](../src/front/module_image.cpp)
can contain several file indices with the same diagnostic path. Older
images with a single index per path retain their original grouping.

Within a translation, [replay](../src/front/module_scope.cpp) compares
the expanded token kind, spelling, spacing, source file and packing.
An include inside braces, parentheses or brackets belongs to the
expansion that opened the surrounding construct. This lets two classes
include the same member fragment even if their aliases differ. Each
previous expansion is reusable once per segment. Distinct expansions
have separate visibility records for overloads and using-directives.
The [tests](../tests/modules.py) import two providers in both orders,
remove their input files, repeat the imports from images and verify that
including one expansion cannot introduce a private sibling overload.

Exporting a function leaves private namespace aliases and using-directives
in its provider. An exported using-declaration can still refer to an alias
introduced by a header. A consumer can introduce its own directive or
include that header to recover the other names.

For a dependent call, [argument-dependent lookup](../src/front/lookup.cpp)
combines visibility at the template definition and instantiation points.
This includes header declarations reachable from the consumer and
private overloads of a named module instantiating the template. Visibility
is checked separately for each function or template in the overload set.
An unrelated module's private header cannot supply a better match.
A non-dependent call retains its definition-time candidates. The
[module tests](../tests/modules.py) exercise both source and image
imports, including a consumer that must not re-export its own helpers.

The export index records a class definition at its defining class-key.
When a provider includes only a forward declaration, its index keeps the
type incomplete even if an importer has already completed the canonical
class. An interface that re-exports the declaration and includes the
definition has a complete layout. Replay validates both views independently,
including their source locations.

An import that re-exports an existing header declaration at the same
qualified name preserves its original lookup point in the header.
For example, a function template can still deduce through an alias
template defined before it. The importing source also retains any
overloads it already included. A later import cannot retroactively
add an overload to ordinary lookup in an earlier template definition.
The tests exercise the source, full replay and import-only views.

When two branches of an import graph supply the same module, replay
checks token inclusion identity and packing before sharing the provider.
The [Windows self-build measurements](windows.md#building-cfcpp-with-its-own-cmake-toolchain)
track the cost of encoding the complete graph.

When directly importing a header unit, a separate preprocessing environment is used. After the import directive ends, the valid macro definitions from the header unit are visible. Repeated imports and diamond imports track the same identity and `#define` of `#undef`. Declarations imported via named modules do not carry these macros. Since C++23, `import std;` and `import std.compat;` provide the currently implemented standard library namespace interfaces and additional global C interfaces, respectively. Header and imported forms of interfaces share entities.

## Current limitations

* cfcpp reads its own interface formats. On Microsoft x64 the [mixed import tests](windows.md) compile the same interfaces with both compilers and link the resulting objects. Other profiles retain cfcpp's module symbol conventions. Cross-module ODR checks, attachment, internal linkage and complex instantiation contexts remain partial.
* Header replay still groups tokens by their presumed source path and inclusion. Redirected `#line` directives, macro-dependent partial definitions and includes split across syntactic scopes require further checks. Module directive preprocessing and macro history remain partial.
* Standard modules are built from the implemented target header files. Feature macros record the module feature version, and standard headers that are not provided as well as missing overloads remain absent. You can check the availability of individual header files using `cfcpp-check --headers`.
* [Module clause test cases](../tests/conformance/cases/modules) verify positive examples and required diagnostics. [Tool tests](../tests/modules.py) additionally check image replay, independent linking, option incompatibility, corrupted metadata, and macro import.
