# Implementation and Verification Scope

This project is based on the publicly available working drafts [N4861](https://timsong-cpp.github.io/cppwp/n4861/), [N4950](https://timsong-cpp.github.io/cppwp/n4950/), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/). Each version has its own language configuration, feature conditions, header file list, and clause numbering. Discrepancies may exist between the working drafts and the official published text or subsequent defect reports.

The [standards review](standards.md) records results by edition and small examples of missed diagnostics. The [engine checkpoint](engine.md#roadmap-checkpoint) tracks embedding, compiler inputs, lifetime observations and native Apple Silicon tests.

The [builtin audit](builtins.md) separates semantic dependencies, optimized operations and candidates for implementation with ordinary C++ templates.

## How to assess coverage

1. Perform `cfcpp-check --matrix file.cpp` on a specific program to verify whether each version can be translated. The compiler may still miss diagnoses or generate incorrect code even when it accepts a program.
2. For a specific library facility, consult the [target library implementation](../lib/c++/include) and the [library test cases](../tests/conformance/cases/library). `cfcpp-check --headers` independently includes each header twice, translates it, and verifies its IR for the chosen edition. `accepted` records whether the check passes. Some headers still lack types, overloads, constraints, semantics, or complexity guarantees.
3. Use the rules in the [test guide](../tests/conformance/README.md) to interpret each clause test. The machine-readable report records the configured compiler, runtime library, and test source snapshot. It distinguishes native execution, Linux user-mode emulation, CPU emulation, C interface models, and the checked VM. Retain each result when the same input runs at multiple optimization levels.
4. Reference differences are evaluated independently according to the specification. The absence of registered expected failures only indicates that there are no corresponding failures currently being tracked in the current test case. Clauses for which tests have not yet been written are not automatically included in the denominator.

5. Use [translation validation](verification.md) to compare two CFIR
   functions over all inputs in the supported integer model. Read the
   domain query alongside the violation query. An empty input domain,
   unsupported instruction or solver timeout leaves the check incomplete.

## Current implementation

| Hierarchy | Current support | Remaining implementation and verification |
|---|---|---|
| Lexical and Preprocessing | [UTF-8, identifiers, NFC and named characters](unicode.md), macro expansion, conditional inclusion, dependency tracking, user-defined literals, and partial C++23/26 preprocessing capabilities | Extreme cases of stringization and concatenation, other source file encodings, boundary diagnostics, and system header compatibility across platforms |
| Syntax and Semantics | Scopes, template deduction and specialization, constraints, [class layout and bit-fields](layout.md), multiple inheritance, virtual base classes, virtual calls, explicit object parameters, RTTI, exceptions, [coroutines](coroutines.md), [C++26 contracts](contracts.md), lambdas, structured bindings, [expansion statements](#expansion-statements), [C++26 reflection](reflection.md), [named reference casts](#named-reference-casts), constant evaluation, and defaulted comparisons | Two-phase lookup for templates, complete access and overload resolution rules, special members, various declarators, and new C++26 language features |
| Modules | [Named modules, partitions, header units, standard modules, and standalone compilation](modules.md) | Cross-unit ODR, full declaration reachability, entity attachment, and template semantics |
| Frontend and middle end | [frontend tree](../src/front/ast.hpp), [CFIR](../src/ir/ir.hpp), validation, control flow graph, dominance relations, constant propagation, partial store forwarding, [small-function inlining](#native-calls-and-x64-registers) and dead code elimination | Whole object semantics, interprocedural analysis, alias analysis, vectorization, and more systematic optimization verification |
| Native backends | [Three instruction encoders and three target file writers](../src/backend), scalar integers, pointers, binary32 and binary64, [variadic arguments](varargs.md), [thread storage duration](threads.md), partial atomic operations | Full platform ABI coverage, vector and aggregate argument passing, long double precision, cross-compiler class object passing, shared-library TLS, exception interoperability, and debugging and unwinding information |
| Standard Library | Project headers, fundamental types and [sequential algorithms](algorithms.md), [views and container conversion](ranges.md), [numeric algorithms and checked integers](numeric.md), [random engines and distributions](random.md), [floating-point math](math.md), [complex numbers](complex.md), [numeric arrays](valarray.md), [data-parallel vectors and masks](simd.md), [time utilities](chrono.md), selected containers, [deques, linked lists, container adaptors, and associative containers](containers.md), [flat associative containers](containers.md#flat-associative-containers), [hive](containers.md#hive), [bitsets](../lib/c++/include/bitset), `span`, [multidimensional views](mdspan.md), [linear algebra](linalg.md), basic range views, [generators](coroutines.md), [dynamic allocation](allocation.md), [shared ownership](ownership.md), [safe reclamation](reclamation.md), [polymorphic memory resources](memory-resources.md), [strings, views, and numeric conversions](strings.md), [error categories](#error-codes-and-error-categories), [paths, directory traversal and file operations](filesystem.md), [C files and formatted I/O](cstdio.md), [multibyte strings and wide characters](multibyte.md), [locales, character conversion, and streams](streams.md), [formatting and printing](format.md), [regular expressions](regex.md), [threads](threads.md#starting-and-joining-threads), [futures and asynchronous providers](futures.md), [senders, schedulers, scopes and tasks](execution.md), and [atomic waits, semaphores, latches, barriers, mutexes and condition variables](synchronization.md) | Many interfaces, ranges, concurrency, locale-specific naming, complex stream states, platform-specific file attributes, dynamic memory, and exception guarantees in partial headers and existing headers |
| Runtime Environment | Linux glibc sysroot tooling, [Windows x64 tools, UCRT startup and MSVC interoperability](windows.md), native Apple Silicon linking and libSystem, [VM guest threads](vm.md#guest-threads) | Full-platform libc interfaces, all CRT entry points, native Windows ARM64 testing and wider macOS SDK coverage, and data race checking across alternative schedules |

The native [exception implementation](threads.md#exceptions) keeps propagation state per thread and shares retained records across threads. A freestanding pool has up to 16 slots per throwing unit. Hosted builds can allocate additional records from the heap. Cross-compiler C++ name mangling, type layout, calling conventions, and exception handling are not yet fully compatible. When interacting with external code, it is advisable to first verify the specific `extern "C"` signatures and target library dependencies.

The [C sorting and search functions](../lib/c++/include/__cf/c_search)
invoke their callbacks through the C++ implementation, so an exception
can propagate back to a cfcpp caller. Sorting uses an in-place heap.
The VM transfers pointer provenance, initialization state and union
membership with each complete record. C++26 `bsearch` distinguishes
mutable and const arrays. The two language linkages for comparator
types still share one representation. See the [edition tests](standards.md#friend-templates-and-c-callbacks-on-windows).

The [sequential algorithms](../lib/c++/include/algorithm) use separate
dereference, assignment and prefix advancement in the copy, fill,
generate, transform and reverse-copy loops. The counted input path
leaves the [next unread value](../tests/conformance/cases/library/algorithm-cursor-stream.cpp)
in the stream. The [prefix iterator tests](../tests/programs/algorithm-prefix-iterators.cpp)
also exercise a write-only output and a hidden postfix operator.
The exception test tracks cursor movement on a failed assignment.
It does not promise rollback of preceding writes.

On `x86_64-windows-msvc`, [mixed object and DLL tests](windows.md)
cover non-virtual multiple inheritance, scalar and array deletion,
secondary dispatch tables, and selected RTTI cross-casts. The
[layout rules](layout.md#non-virtual-bases-on-microsoft-x64) preserve
the identity of zero-size bases. [Virtual inheritance](layout.md#virtual-base-class)
uses Microsoft vbptrs for empty and nonempty shared bases. The
[polymorphic test](../tests/abi/msvc_virtual_polymorphic.cpp) checks
dispatch through a shared root, including a secondary vfptr and
covariant returns. Mixed [RTTI](windows.md) covers shared and
repeated bases, including callbacks during construction where the
active class supplies a displacement field. [Deletion across objects
and DLLs](windows.md) includes a virtual destructor in shared storage
and arrays with nested elements. A nonempty array dispatches through
the provider's first element. An empty array uses the allocation
cookie directly. [Stack unwinding](windows.md#stack-unwinding) supports
an MSVC throw and catch across passive cfcpp frames. Interoperability
with intervening cfcpp cleanup or catch handlers remains unverified.

## Calling class objects through conversions

[Overload resolution](../src/front/call.cpp) considers implicit
conversions to a function reference, function pointer or reference to
a function pointer alongside `operator()`. The
[surrogate candidates](https://timsong-cpp.github.io/cppwp/n5050/over.call.object)
use the object as their first argument. A call can be ambiguous if
a [better object conversion competes with a better explicit argument](../tests/conformance/cases/diagnostics/surrogate-call-crossed.cpp).
Explicit member syntax such as `obj.operator()(x)` searches the named
member directly.

Only the chosen conversion enters the expression tree. The
[object and conversion](../tests/conformance/cases/language/surrogate-call-order.cpp)
run once before argument evaluation. The indirect call preserves
reference results and checks list-initialized parameters for narrowing
and explicit constructors. Tests include inherited conversions,
a shared virtual base, deleted or private functions, constrained
conversions and C++23 static call operators. Other combinations of
constraints, explicit object parameters and inherited overload sets
still need comparison.

A qualified unscoped enumerator in `obj.Kind::value` must also belong
to the class or a base. Lookup uses the named enum even when another
member hides the enumerator. The [object expression](../tests/conformance/cases/language/enum-object-evaluation.cpp)
is evaluated once. Adding values of distinct enums is tested
[through C++23](../tests/conformance/cases/language/enum-object-base-arithmetic.cpp)
and [as an error in C++26](../tests/conformance/cases/diagnostics/enum-object-base-mixed.cpp).

## Braced parameters and auto lists

An argument such as `T({a, b})` can supply a constructor parameter
directly or initialize a temporary used by a copy or move constructor.
The [overload resolver](../src/front/call.cpp) checks whether that
temporary would need an explicit constructor. A nested list in the
second phase of [list initialization](../src/front/init.cpp) also
restricts conversions to the same class. These decisions matter when
constructing the compiler's own in-memory file map.

For `auto` lists and range-for initializers, the
[deduction pass](../src/front/declarator.cpp) uses the typed clauses
to infer a common element type. It can then check a nested list or
resolve an overloaded function against that type. A list with no
deducible clause still fails. The [Windows checks](standards.md#braced-arguments-and-deduction-on-windows)
compare all three editions, including diagnoses after substitution.
These tests do not settle every combination of user-defined conversions,
default arguments and list initialization.

## Range access, specialization and lifetime

The parser and module reader share the range-for binding rules. Ordinary
arrays need a known bound. For a class, finding both member names selects
the member path even if one declaration is unsuitable. Otherwise
argument-dependent lookup supplies the endpoints. Iteration copies
lvalue iterator results. Lookup in templates tracks local declarations,
aliases, defaults, nested calls and the implicit endpoint expressions.
A consumer can use the exported range after removal of the interface
source in both module image modes.

The frontend queues virtual definitions needed for runtime dispatch and
keeps constexpr bodies available to constant evaluation. Deferred
requests retain the instantiation chain for diagnostics. In explicit
specializations, an operator name such as `operator[]` can stand alone
or carry an argument list. A written `<>` still selects a template.
For a reference downcast, a viable conversion from the derived object's
base subobject retains object identity, even when a constructor would
accept that base. This matters when returning references from iterators.

[Jump analysis](../src/front/jump.cpp) compares the automatic objects
active at each end of a goto or switch edge. It schedules destruction
when leaving a scope, supports vacuous initialization on entry and
rejects bypassed non-vacuous initialization and invalid handler entry.
The VM creates checked allocations for the active lifetimes. Native
lowering can reuse stack slots on backward edges. See the
[focused checks and open questions](standards.md#range-lookup-specialization-and-control-flow-on-windows).

## Nested friends and qualified template names

A [qualified class definition](../src/front/record.cpp) uses the
namespace of its outermost class. Hidden friends participate in
[argument-dependent lookup](../tests/conformance/cases/language/enclosing-friend-map.cpp)
even if a block has imported an unrelated function. A matching namespace
declaration can expose the friend to qualified lookup.

For a nested class template, the point at which its definition was
saved can be later than the enclosing template's ordinary lookup point.
[Friend lookup](../src/front/access.cpp) uses this distinction to find
an earlier sibling template and reject a later declaration. An
[out-of-line definition](../tests/conformance/cases/templates/enclosing-friend-partial-outside.cpp)
can see siblings that were unavailable at the primary declaration.
Virtual bodies that require a complete enclosing class wait until its
later members are visible. A [listener destructor](../tests/conformance/cases/language/enclosing-friend-listener.cpp)
tests the lifetime and access effects together.

The [parser](../src/front/parser.cpp) looks past the optional `template`
in a qualified type name. This matters for [local declarations](../tests/conformance/cases/templates/qualified-prefix-namespace-template.cpp),
[braced conversions](../tests/conformance/cases/templates/qualified-prefix-nested-conversion.cpp)
and [member parameters](../tests/conformance/cases/templates/qualified-prefix-parameter.cpp).
It still checks whether the name can denote a template.
[Targeted results](standards.md#enclosing-classes-and-qualified-template-names-on-windows)
include the outstanding reference differences. Full dependent lookup,
inherited friend declarations and cross-module binding still need review.

## Template bindings across module boundaries

A call argument in a template image can be an expression or a
[braced list](../tests/conformance/cases/modules/semantic-argument-clauses.cpp).
The importer keeps empty, nested and designated lists intact until
overload resolution. It expands [packs](../tests/conformance/cases/modules/semantic-argument-pack.cpp)
and checks the selected parameter's copy-list-initialization. Cases cover
[callbacks, member calls and ADL](../tests/conformance/cases/modules/semantic-argument-callback.cpp),
constructor arguments and failed requirements. A direct-initialization
marker on a call argument is rejected when reading an interface.

A declaration-only interface now carries block aliases, local declaration
types, initializer forms and the enclosing alias types needed by a
[nested lambda](../tests/conformance/cases/modules/semantic-block-lambda.cpp).
An importer can reconstruct the scope of a branch or loop, deduce a
local type and check initialization and destruction. The definition
check distinguishes a [qualified type](../tests/conformance/cases/templates/qualified-decl-reference.cpp)
followed by a declarator from a
[product](../tests/conformance/cases/diagnostics/qualified-decl-product.cpp).
A declaration in a non-dependent base can hide an outer alias.
[Dependent bases](../tests/conformance/cases/templates/pattern-binding-dependent.cpp)
are handled separately. Binding an alias also checks access through
the path used to name it.

[Character literals](../tests/conformance/cases/modules/semantic-character-types.cpp)
keep their type and token category in a template image. This preserves
overload selection, the return type deduced by `auto` and the
[distinction between a zero character and the integer literal zero](../tests/conformance/cases/diagnostics/character-null-dependent.cpp)
when initializing a pointer. The [Windows importer checks](standards.md#default-arguments-and-calls-through-class-objects-on-windows)
exercise these paths with the interface source removed. General
cross-module lookup, reachability and ODR checks remain partial.

## Scope and type dependence in template definitions

The [definition check](../src/front/template.cpp) keeps the declaration
point and type dependence of local arguments. A function call with a
fixed parameter or local scalar can require a declaration before any
instantiation. A dependent operand can defer lookup. The
[statement boundaries](../src/front/lexical.hpp) determine where a
binding stops hiding an outer name, including an initializer followed
by both arms of an `if`. The tests exercise
[declaration order](../tests/conformance/cases/templates/definition-local-point.cpp),
[fixed parameters](../tests/conformance/cases/diagnostics/definition-local-parameter.cpp)
and [member pointers](../tests/conformance/cases/templates/definition-local-member-pointer.cpp).
Class template member bodies also see later declarations in the
complete class and fixed base members. Definition checks enter nested
classes and lambdas, and inspect fixed operands of `sizeof`, `alignof`,
`noexcept` and casts. A local [alignment specifier](../tests/conformance/cases/diagnostics/alignment-declaration-bound.cpp)
is checked before the declaration introduces a name. General expressions
and dependent bases still need more coverage.

A [template argument bound at an earlier point](../tests/conformance/cases/modules/semantic-local-template.cpp)
carries its template identity into substitution. Applying that argument
preserves the original access check. An explicit new reference to a
private template still requires access. Global qualification also
survives lookup in the importing module. See the [cross-target results](standards.md#class-template-lookup-and-dependent-declarations-on-windows).

[Parser scope snapshots](../tests/frontend_module.cpp) allocate lookup
tables when the first binding is inserted. Constant evaluation can
assemble the reachable functions for a closed expression. The
[Windows measurements](windows.md#reducing-constant-evaluation-work)
check output identity on two compiler sources and an LLVM translation
unit. These changes reduce compilation work without changing the
language profiles.

An imported [variable template-id](modules.md#variable-template-applications)
retains provider lookup and the arguments needed for specialization
selection. A [functional conversion](../tests/conformance/cases/modules/semantic-construct-target.cpp)
keeps its target and initializer form until substitution. The importer
uses the ordinary initialization rules after argument expansion.
[Independent Windows consumers](standards.md#independent-windows-module-consumers)
exercise both features without provider sources. Unsupported definitions
still need token replay and are rejected by `--module-semantic-only`.

A [qualified friend constructor](../tests/conformance/cases/language/qualified-grant-ctor.cpp)
uses the granting declaration's target class for member lookup. A leading
`::` selects global scope even when a declaration has a return type.
Ordinary lookup for a [non-member operator](../tests/conformance/cases/language/operator-nonmember-scope-friend.cpp)
skips class scopes. Member candidates and friends found through argument
types still participate separately.

When a type is incomplete, instantiation can defer runtime cleanup.
[Constant evaluation](../tests/conformance/cases/templates/incomplete-body-destructor-evaluation.cpp)
can require the body earlier. Other checks cover the class value after a
[conditional conversion](../tests/conformance/cases/language/conditional-class-value-indexed.cpp)
and [floating overload resolution](../tests/conformance/cases/library/floating-abs-cstdlib-double.cpp)
with `<cstdlib>` alone. The [Windows results](standards.md#definition-time-lookup-and-specialization-on-windows)
record reference differences.

## Dependent type names and local declarations

[Qualified lookup](../src/front/parser.cpp) tracks dependence through
member aliases, namespace-qualified specializations and nested classes.
For a [terminal template-id](../tests/conformance/cases/diagnostics/dependent-prefix-terminal-alias.cpp)
in a type-only context, the parser applies the C++23 rule from that
edition onward. An intermediate qualifier can still require `template`.
A block declaration or an unqualified free function parameter can need
`typename` even after the template-id has been disambiguated.

When probing a dependent static call, the [specifier parser](../src/front/declarator.cpp)
checks the final name before diagnosing a missing disambiguator. A
[missing member](../tests/conformance/cases/templates/dependent-prefix-absent-parameter.cpp)
can make a requirement false. The template definition check also
recognizes a [local declaration after attributes](../tests/conformance/cases/templates/attribute-local-pointer.cpp)
and checks parameter hiding before instantiation. More work remains
on dependent expressions in initializers and complete definition-time
lookup of local arguments.

## Grouped declarations and block lookup

The [declarator parser](../src/front/declarator.cpp) examines nested
parameter clauses when deciding whether a parenthesized construct can
be a declaration. Compare a [braced conversion](../tests/conformance/cases/language/declarator-group-braces.cpp)
with a [function parameter](../tests/conformance/cases/language/declarator-group-nested-function.cpp).
The tests also check function and array parameter adjustments,
parenthesized names, exception specifications and temporary expressions.

Block scopes distinguish typedef-names from tags, even when they denote
the same type. A name introduced by `using N::S` can be a tag. An alias
`using S = N::S` introduces a typedef-name. A variable or function can
hide the tag for ordinary lookup. [Elaborated lookup](../tests/conformance/cases/language/block-lookup-imported-elaborated.cpp)
can recover it. An equivalent typedef may be repeated, while collisions
with functions, objects and namespace aliases are diagnosed in either
declaration order. See [the reference comparison](standards.md#dependent-defaults-and-block-declarations-on-windows).

## Template bodies and deduction

[Partial ordering](../src/front/partial.cpp) completes omitted template
arguments using the primary declaration and the earlier arguments of the
pattern. This applies to function overloads, to the specialized template
itself and to template-ids nested inside the specialization. Dependent
[alias chains](../tests/conformance/cases/templates/ordering-default-alias-pointers.cpp),
reference collapsing, qualifiers and constant parameters participate in
the comparison. For fixed template template parameter lists of different
lengths, compare the common arguments and retain deductions on each
side. A repeated parameter can still leave the patterns
[incomparable](../tests/conformance/cases/diagnostics/ordering-default-class-head-cross.cpp).

An enclosing class pack already has a length when its member templates
are compared. [A recursive call](../tests/conformance/cases/templates/order-enclosing-pack-recursive.cpp)
can select the overload whose integral argument equals that length.
Ordering with a constant parameter whose type itself depends on an
earlier slot still needs work, including GoogleMock's variadic matchers.

Fixed types are looked up in the declaration's scope. For example,
`std::ostream *` and `::std::ostream *` can denote the same type in two
printers found by ADL. Their other parameters then determine which
overload is more specialized. A [different local declaration](../tests/conformance/cases/templates/order-fixed-shadow.cpp)
with the same spelling keeps its own identity. A fixed alias for a
[function pointer](../tests/conformance/cases/templates/order-concrete-fnptr.cpp),
array or member pointer contributes its declarator layers to the
comparison. Integral arguments are compared after conversion to the
parameter's type. For `template<auto>`, the [deduced type](../tests/conformance/cases/templates/order-concrete-argauto.cpp)
is part of the identity.

Call deduction applies an explicitly supplied template to its arguments
before trying candidate base classes. In
[the two-base example](../tests/conformance/cases/templates/order-bound-two.cpp),
`sum<Box>` can deduce from the `Box<int>` base even though the object
also has an `Alt<int>` base. In [a pack expansion](../tests/conformance/cases/templates/order-bound-pack.cpp)
the elements can have different types while the template stays fixed.
A qualified member of the same spelling does not bind the template
parameter. A [trailing return type](../tests/conformance/cases/templates/order-bound-trailing.cpp)
can still deduce it after `->`.

A partial specialization repeating the primary's parameters needs
a stronger associated constraint. Renaming parameters or spelling a
type through an identity alias is insufficient. Mixed parameter packs,
non-deduced expressions and other template head forms need further
review.

The [partial ordering code](../src/front/partial.cpp) keeps a template
name separate from its argument list. Two occurrences of `X` can match
different specializations of the same template. A fixed template and a
repeated type argument can impose independent requirements, so neither
candidate necessarily wins. [Pointer-to-member patterns](../src/front/function_pattern.cpp)
retain the declaring class and member type separately, even under
pointers, references, array declarators and qualified function types.
The [tests](standards.md#template-ordering-and-expression-lifetimes-on-windows)
include partial specializations and ordinary calls. Deducing different
template heads with defaults and packs still has open cases.

The [redeclaration checker](../src/front/redeclaration.cpp) merges
namespace and static member variable templates. It retains defaults,
compares dependent object types and array bounds, and binds a prior use
to a later definition with the original arguments. A partial specialization
has its own pending uses. The [instantiation code](../src/front/specialization.cpp)
checks explicit requests against the selected declaration. An extern
instantiation can leave the initializer unevaluated while still supporting
deduction and constant evaluation when needed. An explicit definition
keeps its symbol available for [independent consumers](windows.md#variable-templates-across-objects).

For static member variable templates, each template head binds its own
parameters before matching the [specialization pattern](../tests/conformance/cases/templates/static-member-pattern-rename.cpp).
When a using directive brings a primary template into scope, the
specialization belongs to the primary's namespace. The
[graph regression](../tests/conformance/cases/templates/specialization-owner-graph-local.cpp)
combines an unnamed namespace, a qualified friend and a dependent call.

The [variable template checks](standards.md#variable-templates-and-separate-compilation-on-windows)
cover both Windows targets and the VM. Cross-module instantiation
ownership, all dependent declarator forms and interchange with other
compilers' TLS initialization protocols remain open. The Windows builds at
`4428b3c8` and `75c81d9e` passed all 15 CTest entries. The suite at
`6cc938c8` passed all 16 with the mixed CMake project. The Linux Release
builds passed 6/6 entries with GCC 14 at `75c81d9e` and 13/13 including
modules with Clang 19 at `2e6d4db8`.

The [template binder](../src/front/template.cpp) forms integer sequences
and selects pack elements with the same converted constant arguments and
substitution rules used for aliases. It publishes all elements of a
constant pack together. A later parameter can expand packs bound by an
[enclosing class](../tests/conformance/cases/templates/member-pack-parameter-deep.cpp).
A qualified name such as `V::T` remains distinct from a template parameter
named `T`. Matching a dependent pack still requires valid conversions
when the supplied template is used. The sequence builtin currently limits
one request to 65,536 elements.

Names in parentheses are recognized before classifying a following list
as function parameters or direct initialization. The same declaration
test is used for ordinary and templated declarations. The original
spelling remains available to the ODR checks.

For implicit runtime function specializations with an available
definition, the [frontend](../src/front/decl.cpp) records the first
body request and its semantic trace context. Each translation unit
drains its own queue. A module interface does so before the private
fragment and before publishing its declaration image. A dependent
call during that drain requests its callee immediately. Ordinary
lookup still uses the definition environment. A later explicit
specialization cannot undo a recorded use. The tests include nested
class completion, hidden friends, constructor initializers, and a
consumer loaded after removing the provider source.

The queue does not postpone placeholder return deduction, required
exception specifications, virtual functions, immediate functions or
explicit instantiation definitions. The current implementation also
checks constexpr bodies eagerly in some runtime contexts. It does
not compare every possible meaning at different instantiation points.
See [temp.point](https://eel.is/c++draft/temp.point) and the
[edition checks](standards.md#windows-template-instantiation-and-object-lifetime).

Class template deduction through a derived argument applies explicit
bindings separately to each candidate base. For a function parameter
whose entire template-id is non-deduced, another parameter or a default
can supply the bindings. The resulting type still has to accept the
argument. A directly deducible type or constant in the same template-id
still participates. The structural pattern reader handles dependent
qualifiers, decltype operands and expressions in known constant slots.
Unrecognized declarators continue through structural deduction.

Overload ranking can see a derived-to-base relationship before checking
access or ambiguity. For member pointers, the class conversion runs in
the reverse direction. A selected conversion through a virtual base
remains invalid. Construction and assignment traits check the selected
argument in an unrelated access context. Further work includes compound
list-initialization sequences and constraints involving overload sets.

A class array alias or extern declaration may precede completion of the
element class. Layout queries need a complete element. An implicit virtual
destructor can wait until destruction is needed, including cleanup during
construction. Microsoft x64 callees request definitions for the class
parameters they destroy even in a translation unit with no calls. See
[parameter cleanup](windows.md#class-parameters-and-crt-ownership).

## Overloaded arguments and class scope

When a destination class has converting constructors, the parameter of
each candidate can supply the target type for an overload set. This
includes function references and pointers to members. The conversion
must still select a unique viable declaration and respect deletion and
access. Callback deduction tries eligible non-template overloads with
the explicit template arguments already bound. A failed or conflicting
trial need not determine the final argument if another parameter
deduces it. Pack expansions in nested function declarators still need
more coverage.

A static function stays an lvalue when used through an object. The
written object expression can have side effects even when no receiver
is passed. For an inherited name, the naming class controls access
through a using-declaration. The same distinction applies to protected
types named from friends and to fields injected by an anonymous union.
The layout projection through a hidden subobject does not start a
second access check on that subobject's type.

An unevaluated dependent field reference keeps the resolved qualifier
even when the substituted class was declared after the template. A
default argument can use a type or namespace as a qualifier when a
parameter hides that spelling in ordinary lookup.

A normal alias declaration may define a record or enumeration, including
a member of a class template. An unnamed union in that position adds no
object to the containing class. Alias templates cannot define those
types. Linkage names for unnamed definitions, cross-unit identity and
the restrictions on unnamed classes with typedef names for linkage
need separate checks. See the [focused comparisons](standards.md#windows-frontend-and-library-checks-through-2485181b).

## Windows driver and compiler interoperability

The [command-line guide](windows.md#driver-options) covers two input
syntaxes. `cfcpp` accepts a subset of GCC and Clang flags. `cfcpp-cl`
selects the MSVC ABI and a subset of CL flags for x64. Specify
`x86_64-windows-gnu` or `x86_64-windows-msvc` when passing an x64 Windows
target. Old GNU object metadata remains readable. Converting the target
name does not convert an object between ABIs.

The driver records preprocessing inputs for Ninja and Make, including
successful header and embed probes and imported interfaces. It handles
ordinary and CL response files separately. The [MSVC tests](../tests/msvc.py)
exchange objects and library archives in both directions with the same
CL options. The [CMake test](../tests/driver_cmake.py) uses a static
archive and checks transitive header invalidation on both sides of the
link. Project-specific compiler checks, debug runtime selection and
arbitrary build flags remain open.

On x64 Windows the compiler and cl exchange scalar and homogeneous
aggregate [vectorcall arguments](../tests/abi/msvc_vectorcall_aggregate.cpp).
Microsoft C++ decoration preserves short names and encodes
[long functions and objects](../tests/abi/msvc_long_name.cpp) at the
4,096-byte threshold. [Microsoft intrinsic vectors](windows.md#microsoft-intrinsic-vectors)
now preserve register widths and calling conventions across object files.
The host executed the 128- and 256-bit paths. The 512-bit path has only
been compiled, linked and disassembled.

For hosted MSVC objects the driver supplies shared CRT default libraries
in `.drectve`. The CL-style `/Zl` option omits them. The
[Microsoft header check](windows.md#driver-options) uses the installed
MSVC and UCRT include paths to compile and run a client of `<cstddef>`.
The broader Microsoft library, compiler intrinsics and exception model
still require work.

The Microsoft x64 guest path can replay selected native dynamic casts
with virtual bases, ambiguous paths and failed reference casts. Eighteen
replays that previously stopped at an unresolved runtime entry completed
after `e4443556`. These checks exercise the guest representation of
the type descriptors. Mixed native objects and DLLs have separate
RTTI tests. Unwinding a C++ exception between runtimes remains open.

The [Windows UUID extension](windows.md#windows-type-identifiers)
uses the canonical type identity of records and enumerations, checks
conflicting redeclarations and preserves values through semantic module
images. The compiler emits a single linkable constant for each UUID.
Mixed cl and cfcpp executions test both the GUID layout and addresses.
Typed pointers with `__unaligned` convert to a suitably cv-qualified
`void *` without a new alignment requirement. The header-order tests
exercise the installed Windows SDK with the bundled C++ headers.

## Operator candidates, lookup and linkage

Built-in three-way comparisons use the category's named constants. They
evaluate each operand once, including when a floating-point comparison
is unordered. Defaulted comparisons also evaluate immediate converting
constructors needed for comparisons with zero. The
[Microsoft comparison client](../tests/abi/msvc_compare.cpp) checks
these operations against a different category representation.

The pointer-to-member relationship queries examine declared fields and
the common initial sequence. This preserves distinctions between union
alternatives at the same offset. The run-time form evaluates each member
pointer expression once. The [reference difference](windows.md#driver-options)
remains visible.

The [Windows reductions](standards.md#lookup-conversions-and-thread-ownership-on-windows)
exercise built-in candidates for unary arithmetic, indirection, logical
operators and updates on class operands. Logical operands use contextual
conversion to bool. A selected built-in logical operator preserves
short-circuit evaluation. Overloaded operators still evaluate both arguments.

The parser tracks the enclosing class while checking a base clause.
Qualified type lookup checks access along the written path before replacing
an injected class name with its canonical type. Dependent enumerators can
participate in substitution and constrained calls. Function pointer
deduction defers non-deduced components until the other arguments have
fixed the template parameters. Nested defaults, access through dependent
bases and arbitrary combinations of constraints still need wider review.

A non-volatile namespace constant can have internal linkage. A class
member first declared `static const` and later defined `constexpr` outside
its class retains the class linkage. Reference variables and volatile
constants also keep their ordinary linkage. Tests exchange these definitions
across independent units, including MSVC objects.

The thread constructor owns the materialized invocation state until
ownership passes to the new thread. Tests cover destruction, moves, swaps,
joins and exceptions while constructing the callable or its arguments.

## Function declarations

A typedef with a function declarator now retains the return type,
parameter adjustments, variadic marker, member qualifiers and exception
specification. A declaration such as `F f;` where `F` is a function type
enters the usual overload set. A definition still needs its own function
declarator. The same rule applies inside a class, a block and a list of
declarators. A sole unnamed nondependent parameter of unqualified type
`void` can be spelled through an alias.
Template arity and redeclaration matching now recognize this spelling
before deduction. An alias template that always denotes `void` can
also spell an empty list. A dependent parameter that becomes `void`
only at substitution still makes the specialization invalid.

For a qualified namespace declaration, the leading type uses lexical
lookup. Parameter and trailing return types, exception specifications
and the initializer use the target scope. A definition must match a
prior declaration there or in its inline namespace set.

Binding a function reference directly can require instantiation just
as taking the address can. Access checks also apply when a static
member is selected by its target type. A reference cast in an unevaluated
operand can select a specialization without instantiating its body.

For C linkage, lookup can encounter the same entity in multiple
namespaces or by argument-dependent lookup. Function selection and
address resolution merge equivalent candidates while keeping the
declarations that contributed defaults. See the [comparison with three
other compilers](standards.md#function-declarations-and-language-linkage).

## Constant objects and reference lifetimes

The template binder compares adjusted constant parameter types when
matching template template arguments, including fixed integral types,
placeholder types, array and function parameters and qualifications.
Matching a template name can succeed before a particular argument is
substituted. Applying it still checks the actual value, conversions and
dependent defaults. A default-initialized specialization of a constexpr
variable template also needs to pass the ordinary initialization checks.

For a constexpr object the evaluator first saves the initialized image.
It checks hypothetical destruction on the initialized object, including
the active member of a union. The initializer runs once. Mutable
subobjects stay outside the hypothetical lifetime, down to individual
bit-fields. Forming a base address checks
bounds but does not itself read the base. The tests distinguish address
formation, reading uninitialized storage, a forbidden mutable read and
leaking storage during destruction. See
[N4950 on constexpr declarations](https://timsong-cpp.github.io/cppwp/n4950/dcl.constexpr)
and [N5050 on constant destruction](https://timsong-cpp.github.io/cppwp/n5050/expr.const.defns).
Literal-type queries follow nested subobjects and account for the draft
difference for virtual bases.

A [shared expression walk](../src/front/temporary.hpp) identifies the
complete object behind direct bindings to fields, array elements and
base subobjects. Local lifetime extension, static backing storage and
C++26 return diagnostics use this information. A reference member or
an ordinary dereference can designate an unrelated object. In particular
`array[i]` and `*(array + i)` need separate treatment for lifetime
extension.

An [initializer list](https://eel.is/c++draft/dcl.init.list) retains
its backing array under the rules for reference binding. The walk
stops before arguments of a parenthesized aggregate initializer.
That affects local cleanup, permanent storage and the validity of a
constant result. A copy of a list whose backing array already has
static storage can still be a valid constant expression. The tests
distinguish reading within the full-expression from retaining a
pointer into a destroyed array.

An [empty conversion to void](https://eel.is/c++draft/expr.type.conv)
has no storage or numeric result. The frontend checks the argument
count after pack expansion. A single parenthesized operand keeps its
side effects. The IR builder emits no constant for an empty conversion.

For [static and thread-local bindings](standards.md#reference-lifetimes-on-windows)
the initializer selects which complete objects to construct. The
compiler keeps them on the cleanup list until the binding succeeds.
This also applies recursively to aggregate members and backing arrays
of initializer lists. Each use of a default member initializer gets
distinct storage when its temporary survives the full expression.
An implicitly initialized array tail expands at most 65,536 such
objects. Larger expansions give `E.init.limit`. Ordinary repeated
values and references to shared objects still use a loop.

A constructor cannot bind a reference member to a temporary through a
member initializer. The check includes selected default member
initializers, even for implicit and inherited constructors. This rule
differs from aggregate initialization with braces. See
[class.base.init](https://eel.is/c++draft/class.base.init) and
[class.temporary](https://eel.is/c++draft/class.temporary).

During constant evaluation, binding a reference to an object checks
the address without loading its value or shrinking its array bounds.
An empty base in the Microsoft layout can have a zero-byte extent.
Its stride still distinguishes it from the position one past it.
The same check applies to reference parameters and results. This
checks designation and bounds, with further work needed on objects
whose lifetimes restart in reused storage.

## Native calls and x64 registers

At `-O2` and `-O3`, the [optimizer](../src/ir/opt.cpp) can substitute
a small straight-line function or a leaf with up to two forward
conditional branches at a direct call. It remaps labels and joins
multiple return paths. Arguments have already
been evaluated, so repeated and unused parameters preserve the caller's
side effects. The definition remains available for address-taking.
Only local or ODR-equivalent definitions explicitly marked by the
frontend qualify. Legacy CFIR, replaceable library fallbacks, DLL
entries, variadic functions, vectorcall, stack allocations and
`noinline` declarations keep their calls. The checked VM and WebAssembly
do not perform this substitution. The pass limits growth per caller
and considers newly simplified wrappers for at most two more rounds.

The [x64 encoder](../src/backend/x64.cpp) can keep block-local integer
and pointer values in R8 through R11 and forward a result in RAX to
the next instruction. Calls, context saves, fixed-register operations
and instructions that require memory restrict the available homes.
Unused inputs need no copy. Short-lived scalar integer and pointer
arguments can use R10 and R11 from the prologue until the first clobber.
An ordinary call can consume them during argument setup. Arguments
needed after a call or across a label can use RBX or R12 through R15
when their uses justify saving and restoring a register. Values that
span blocks use exclusive registers. Other values can share a register
over disjoint local intervals. The remaining values use stack slots.
The encoder can reconstruct ordinary stack addresses and integer constants, fold
signed field displacements into memory operands and reuse a comparison's
flags in a branch. It checks sign extension before selecting a 64-bit
store with a 32-bit immediate. Over-aligned objects retain their adjusted
pointers and `ldmxcsr` retains a memory operand.
The [COFF tests](../tests/backend.py) check section selection and unwind
records for functions with and without local stack allocation.

Measurements on three files from `e949bd2b` used C++23 and
`x86_64-windows-msvc`. The first comparison optimized the same input
with and without the optional `inline_candidate` property. The second
passed byte-identical inlined CFIR to the encoders before and after
`e9223b88` and summed the sizes of COFF text sections.

| Source | Direct calls before | Direct calls after | Text bytes before register allocation | Text bytes after |
| --- | ---: | ---: | ---: | ---: |
| `src/ir/opt.cpp` | 2,344 | 2,082 | 323,839 | 227,189 |
| `src/front/lookup.cpp` | 6,673 | 5,734 | 710,506 | 513,098 |
| `src/front/init.cpp` | 3,518 | 3,071 | 384,817 | 276,234 |

Direct calls decreased by 13.1% across these inputs. Inlining alone
increased text from 1,398,525 to 1,419,162 bytes. Register allocation
then reduced it to 1,016,521 bytes. The [self-build measurements](windows.md#timing-the-self-built-compiler)
also compare CPU time and output on identical driver requests.

At `-O2` the [optimizer](../src/ir/opt.cpp) forwards the value of a
single store to loads in blocks dominated by that store. The stack
object must be private, non-volatile and accessed at one type and size.
Functions with a saved context keep the block-local rule. Multiple
stores and paths bypassing the definition are covered by the
[IR tests](../tests/run.py). The checked VM retains its memory operations.

The same three sources from `e949bd2b` were compiled again with the
changes through `7c733a73` using C++23, `-O2`, `-DNDEBUG` and the MSVC ABI.
The COFF text totals were 147,545, 342,295 and 183,130 bytes respectively,
672,970 in all. This is 33.8% less than the previous 1,016,521 bytes.
This comparison includes the frontend and optimizer changes between
the two builds. It measures code size independently of execution time.
A separate [timing run](windows.md#timing-the-self-built-compiler)
measured 34.5% and 35.2% less CPU time for the records and modules
inputs than the previous register-allocated build.

Two further comparisons used `json.cpp`, `token.cpp`, `literal.cpp`
and `opt.cpp` at C++23 `-O2` on the MSVC target. The first counts
direct calls before and after adding branch inlining in `7f859254`.
The second uses identical inlined CFIR for both encoders and isolates
the register allocation change in `ce890c73`.

| Source | Calls before | Calls after | Text bytes before | Text bytes after |
| --- | ---: | ---: | ---: | ---: |
| `json.cpp` | 1,447 | 1,351 | 84,498 | 81,069 |
| `token.cpp` | 7,173 | 6,987 | 248,968 | 239,444 |
| `literal.cpp` | 1,531 | 1,485 | 74,858 | 71,245 |
| `opt.cpp` | 2,614 | 2,452 | 166,938 | 157,372 |

Register allocation reduced text by 4.5% in this sample, from 575,262
to 549,130 bytes. Unwind data grew from 19,112 to 22,408 bytes.
Combined object size fell from 2,923,036 to 2,899,660 bytes. The
[Windows tests](windows.md#preserving-registers-across-x64-calls)
also check execution and recovery of the caller's registers.

## Program reachability

`--gc-ir` selects functions and data after semantic checking and IR
merging. A program starts at `main` or `--entry=name`. Pass
`--keep-symbol=name` once per additional IR symbol required by native
objects, dynamic lookup or external callbacks. The compiler retains
startup, shutdown, TLS callbacks, initialization hooks of live TLS
objects, DLL exports and transitive references through instructions
and data relocations. Missing roots and multiple strong definitions
remain errors. The option does not inspect external object files,
analyze runtime symbol names or apply to shared library builds.
Ordinary compilation keeps strong definitions for separate clients.
The [COFF section options](windows.md#building-a-cmake-project) work at
the object and link stages. A linker can remove individual packaged
definitions even when it has no IR. Weak definitions remain eligible
for coalescing. A separately compiled duplicate strong definition
still fails to link.
The [LLVM applications](windows.md#linking-a-closed-llvm-program)
exercise separate IR builds of integer arithmetic, container growth
and JSON parsing with error formatting. Their reference executables
link against a complete MSVC archive. The [full archive
check](windows.md#complete-support-and-demangle-archives) now compiles
all 171 Support and Demangle C++ files with cfcpp, using cl for five
C files. The [LLVM tools](windows.md#assembling-and-inspecting-llvm-outputs)
cover 17 executables and 36 archives built from one cfcpp revision,
including LLVM's bitcode writer, disassembler and profile utilities.
The project lists, SDK, linker, C compilation and MASM objects still
depend on the host toolchain. The run used the native PDB reader without DIA.

## Constructors and separate definitions

A [base initializer](../tests/conformance/cases/templates/ctor-base-pack-dual.cpp)
can depend on a class pack and a constructor template pack. For example,
`Base<I>(value)...` pairs each index with one value. The parser keeps the
ellipsis when saving the constructor definition. Instantiation checks
the pack lengths and selects each constructor separately. A nested
[forwarding example](../tests/conformance/cases/templates/ctor-base-pack-nested.cpp)
also expands a separate type list inside each base. Tests include empty
packs, a following member initializer and out-of-class definitions.
Eleven sources passed 54 observations per target on the VM and both
Windows x64 ABIs. The separate cl reference passed 33/33 across the
three language modes.

An empty list can select a deleted default constructor even when there
are inherited constructors. Selection of a constructor template for a
base or member now uses the actual initialization context, including
array elements and access checks. The implicit exception specification
accounts for a potentially throwing default argument. Instantiation
of the selected body can wait until the definition is needed. More
combinations with virtual bases and constrained overloads remain open.

An explicit instantiation definition of a class includes a user-provided
member defaulted outside the class when the definition is visible at
the point of instantiation. Distinguishing this case from defaulting at
the first declaration restored the constructor needed by LLVM's
`AnalysisManager` in a separate object. The [Windows tool
tests](windows.md#assembling-and-inspecting-llvm-outputs) exercise that
link. Dedicated provider and consumer cases also check declaration order,
suppressed instantiation and deleted members.

The parser checks class-head attributes on both ordinary and template
definitions independently of packing. This restores the C++26 diagnostic
for applying `[[indeterminate]]` to a class, including an unused template.

## Class lookup and friend declarations

[Ordinary lookup](https://timsong-cpp.github.io/cppwp/n5050/basic.lookup.unqual)
accounts for variables, fields and functions that hide types. A
[qualifier](../tests/conformance/cases/templates/hidden-type-qualifier-inherited.cpp)
can still find the hidden class in a base. An enclosing field can supply
a type or an [unevaluated operand](../tests/conformance/cases/templates/enclosing-field-dependent-method.cpp)
in a nested class. Evaluating it requires an object, even when a
[same-named global](../tests/conformance/cases/diagnostics/enclosing-field-value.cpp)
would otherwise be available. A qualified operator call after a
class template-id is parsed as an expression, including in a
[copy constructor](../tests/conformance/cases/templates/qualified-operator-copy.cpp).

A [qualified friend](https://timsong-cpp.github.io/cppwp/n5050/dcl.meaning)
must match an existing declaration in the nominated namespace or its
inline namespace set. A template-id can grant access to just one
[function specialization](../tests/conformance/cases/templates/friend-function-dependent-id.cpp).
An ordinary overload with the same parameter types retains its own
access rights. For a [qualified friend template](../tests/conformance/cases/templates/friend-qualified-primary-dependent-result.cpp),
lookup identifies the primary in the nominated scope while the result
and parameter types can still use aliases private to the granting class.
A qualified member must also be
[accessible](https://timsong-cpp.github.io/cppwp/n5050/class.friend).

Dependent qualifiers and independently compiled modules need further
review. For example, cfcpp accepts a friend declaration with a single
template head for a member template of `A<int>` when the enclosing
specialization is implicit. GCC 14 and Clang 19 reject this form.

## Elaborated type specifiers

An [elaborated type specifier](https://timsong-cpp.github.io/cppwp/n4950/dcl.type.elab)
can introduce a class in the nearest enclosing namespace or block.
For example, in `struct A { struct S *p; };` a new `S` belongs to the
enclosing scope. A separate `struct S;` inside `A` declares a nested
class. Type-only lookup distinguishes a [using-declaration](../tests/conformance/cases/language/elaborated-tag-using-declaration.cpp)
from a [same-spelled typedef-name](../tests/conformance/cases/diagnostics/elaborated-tag-alias-spelling.cpp).

In a template a non-dependent parameter type can introduce a class
[needed by a later template](../tests/conformance/cases/templates/elaborated-tag-signature.cpp)
even when the first template is never instantiated. Earlier members
retain their original lookup point. A class in a non-dependent base
can supply the tag. A [dependent base](../tests/conformance/cases/templates/elaborated-tag-dependent-base.cpp)
does not participate in this search at definition time. Further work
includes more complex dependent base lists and imported declarations.

## Class template completion and assignment

A nested class of a class template can be declared in the outer class
and [defined separately](../src/front/member_definition.cpp). The
definition keeps the enclosing template bindings, including packs and
partially specialized classes. A type alias in the template cannot
introduce a class with an elaborated type specifier. Definition-time
checks still reject fixed incomplete by-value parameter and return
types in a function definition.

[Member definitions](../src/front/decl.cpp) that need a forward-declared
type can wait until the end of the translation unit. In a module
interface the first boundary precedes the private fragment. Deduced
return types, exception specifications, constraints, default arguments
and immediate calls keep their own points of use. Changes of meaning
between instantiation points can still be ill-formed without a required
diagnostic. See the [Windows checks](standards.md#member-instantiation-and-assignment-on-windows).

A class using-declaration such as `using Base::operator=;` can introduce
the base's implicit copy and move assignments. The derived class still
declares its own operations. [Member lookup](../src/front/assignment.cpp)
creates a callable function when an overload set, an explicit call or a
pointer to member needs one. A const subobject or a move-only member
can delete the selected assignment. Exception propagation through
defaulted functions takes account of calls to subobject operations made
during lowering. The [module checks](../tests/modules.py) remove the
source before importing the declaration image and verify access,
deletion and the identity of the resulting member pointers.

A qualified call such as `Right::read()` in a member function retains
the path through `Right` when two bases share the declaration but have
distinct subobjects. Qualification suppresses virtual dispatch.
[Qualified lookup](../src/front/parser.cpp) keeps the resolved type of
a substituted base even if the class first appears after the template
definition. Interactions between names visible at definition and
injected names introduced by substitution still need review, as do
conversion-type-ids in dependent member using-declarations.

## Predefined language macros

The [feature table](../src/front/predefined.hpp) records a separate
date for each draft. A zero entry leaves a name undefined. The
[C++20](../tests/conformance/cases/preprocessor/features-20.cpp),
[C++23](../tests/conformance/cases/preprocessor/features-23.cpp) and
[C++26](../tests/conformance/cases/preprocessor/features-26.cpp)
checks compare the values and literal types with
[N4861](https://timsong-cpp.github.io/cppwp/n4861/cpp.predefined),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/cpp.predefined) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/cpp.predefined).
These dates select language revisions. Individual features still have
the implementation limits described on this page.

The [target predefines](../src/front/pp.cpp) include byte order, floating
point sizes, significand lengths and exponent bounds. All nine targets
use little-endian byte order. The current arithmetic model uses binary64
for `long double`, even on targets with 16-byte object storage. Use
`__LDBL_MANT_DIG__` to distinguish precision from object size.

Hosted targets define `__STDCPP_THREADS__`. The default allocation
alignment is 16 with the target's `std::size_t` type, including on
[Windows](../tests/conformance/cases/preprocessor/predefined-allocation.cpp).
The preprocessor diagnoses attempts to change standard predefined names
in all three modes. The
[attribute query](https://timsong-cpp.github.io/cppwp/n5050/cpp.cond)
expands macros before checking the attribute token. An unknown vendor
attribute yields zero. The extension `cfcpp::literal_max` yields one.

## Binary resources

C++26 [resource inclusion](https://timsong-cpp.github.io/cppwp/n5050/cpp.embed)
uses the header search paths for regular files. A quoted name first searches
the directory of the including file. The resource width is eight bits per
byte. Both `#embed` and `__has_embed` apply `limit` before checking the
implementation limit of 1,000,000 selected bytes. A zero count selects
`if_empty` and suppresses both `prefix` and `suffix`.

The [query](https://timsong-cpp.github.io/cppwp/n5050/cpp.cond) returns
`__STDC_EMBED_NOT_FOUND__` for missing resources or unsupported parameters.
An empty selection returns `__STDC_EMBED_EMPTY__`. Only an actual directive
adds an `embedded` edge to the full dependency report, including when it
selects an empty sequence.

## Name-independent declarations

In C++26 a [name-independent declaration](https://timsong-cpp.github.io/cppwp/n5050/basic.scope.scope)
can introduce another `_` in the same scope. Each object retains its
initialization, storage and lifetime. An earlier use of a unique declaration
remains valid. Once lookup finds two declarations in the same scope,
referring to `_` by name is ambiguous, including in an unevaluated operand.
Structured bindings can still select repeated data members by position.
[Reflections of repeated members](../tests/conformance/cases/library/reflect-independent-fields.cpp)
retain separate declaration identities for annotations, splices and
member pointers. This includes [injected members](../tests/conformance/cases/library/reflect-independent-generated.cpp)
and [imported declarations](../tests/conformance/cases/modules/reflect-independent-import.cpp).
Repeated unnamed bit-fields appear in `members_of` in declaration
order. They do not appear in `nonstatic_data_members_of`.

The [block scope rules](https://timsong-cpp.github.io/cppwp/n5050/basic.scope.block)
give a function body and a loop body their own scope. A single local
placeholder can therefore hide a parameter or loop variable. An exception
declaration and the body of its handler share a scope. This distinction
affects lookup when the handler declares a second placeholder.

## Friend type lists

C++26 [friend type declarations](https://timsong-cpp.github.io/cppwp/n5050/class.friend)
accept comma-separated type specifiers and pack expansions. A specialization
such as `friend Reader<T>...;` grants access to each resulting class.
The compiler needs the identity of each specialization before it needs
the definition. This allows a reader to derive from the granting class.
An empty pack grants no access. Non-class types in the list are ignored.

A [template declaration](https://timsong-cpp.github.io/cppwp/n5050/temp.pre)
that declares a friend type still requires a single specifier. A parameter
pack **inside** a template-id, as in `friend class Reader<T...>;`, names
one specialization in all three modes.

## Rewritten comparisons

[Comparison lookup](../src/front/comparison.cpp) collects direct, rewritten,
and reversed overloads. [Overload resolution](../src/front/call.cpp)
compares conversions in the original operand order, including the implicit
object of a reversed member. A [better conversion](../tests/conformance/cases/language/comparison-rewrite-better.cpp)
can select a reversed function. When all preceding criteria tie, a direct
overload wins over a rewritten overload and a forward rewrite wins over a
reversed one.

The frontend applies the [C++23 rewrite target rule](https://timsong-cpp.github.io/cppwp/n4950/over.match.oper)
as a defect correction in C++20 as well. A corresponding `operator!=`
disables equality rewriting. Template comparisons use the declarations,
including [return types](../tests/conformance/cases/language/comparison-rewrite-template-result.cpp)
and constraints, before substitution, and match
[mixed explicit and implicit object parameters](../tests/conformance/cases/language/comparison-rewrite-explicit-template.cpp)
as well as
[dependent type and alias templates](../tests/conformance/cases/language/comparison-rewrite-template-alias.cpp).
Class operands with non-explicit conversion functions also compete against
[built-in comparison operators](../tests/conformance/cases/language/comparison-rewrite-builtin.cpp).

## Abbreviated function templates

The [declaration parser](../src/front/decl.cpp) uses the ordinary template
declaration path after identifying a generic parameter. A [prior call](../tests/conformance/cases/templates/abbreviated-rebind.cpp)
can use a declaration whose parameter names are supplied by a later
definition. A written template head and its equivalent abbreviated
declaration share the same specializations. Class members retain the
[enclosing template bindings](../tests/conformance/cases/templates/abbreviated-enclosing.cpp)
when defined out of class.

The [invented parameters](../src/front/template.cpp) follow the written
parameters in declaration order. Later parameter declarations may depend
on the earlier types. See the [edition comparisons](standards.md#abbreviated-function-templates)
for the scope of the checks.

## Deducing nested template arguments

The [matcher](../src/front/match.cpp) checks fixed arguments of a
deduced template-id and the defaults for omitted arguments while
[searching base classes](../tests/conformance/cases/templates/deduce-fixed-base.cpp).
The same check applies to [class and variable specializations](../tests/conformance/cases/templates/specialize-default-variable.cpp)
and reverse deduction through an alias. The primary declaration supplies
the scope for a default. A [dependent default](../tests/conformance/cases/templates/specialize-default-partial.cpp)
can refer to earlier arguments, and a placeholder constant parameter
retains its [deduced type](../tests/conformance/cases/templates/specialize-default-auto.cpp).
Arguments supplied explicitly are available for dependent checks before
constraint satisfaction. An [alias template](../tests/conformance/cases/templates/deduce-fixed-alias.cpp)
can supply the fixed argument. Ordinary function parameters still admit
implicit conversions during overload resolution.
A [class pack](../tests/conformance/cases/templates/member-pack-pair-prefix.cpp)
can contribute fixed parameters before a member template deduces its own
pack. When the two packs share an ellipsis, each argument must match
the corresponding class element. Import preserves this rule for
[member signatures](../tests/conformance/cases/modules/semantic-member-pair-prefix.cpp)
and [constant arguments](../tests/conformance/cases/modules/semantic-member-pair-expression.cpp).

An explicit [function template argument](../tests/conformance/cases/templates/explicit-pack-kind-cast-pair.cpp)
can start with a type name and still denote a value. Overload resolution
checks each pack element, including [template names](../tests/conformance/cases/templates/explicit-pack-kind-template-template.cpp).
An [imported constant](../tests/conformance/cases/modules/semantic-kind-match-direct.cpp)
carries a type for evaluation but cannot itself fill a type parameter.
[Empty packs](../tests/conformance/cases/diagnostics/explicit-pack-kind-empty.cpp)
can still leave the call ambiguous.

An [imported call](../tests/conformance/cases/modules/semantic-call-pack-outer-mixed.cpp)
may use a pack both as a single element of a fold and as a full list
in the same template-id. The explicit argument patterns also preserve
[array bounds](../tests/conformance/cases/modules/semantic-form-pack-offset.cpp)
and [unevaluated member calls](../tests/conformance/cases/modules/semantic-form-pack-call-xvalue.cpp).
An empty expansion in an explicit argument list preserves the
`<>` and excludes ordinary overloads. Type operands inside an argument
can use [function parameters](../tests/conformance/cases/modules/semantic-decltype-ptr.cpp)
and [requirement locals](../tests/conformance/cases/modules/semantic-decltype-local-ref.cpp)
after import. The image keeps the declarator layers of a
[pointer to an array](../tests/conformance/cases/modules/semantic-decltype-ptrarray.cpp)
and handles [reference collapsing](../tests/conformance/cases/modules/semantic-decltype-lvalue.cpp).
Unsupported expression and declarator forms still require replay.

A [transformed alias pack](../tests/conformance/cases/templates/alias-deduce-nested-pack.cpp)
projects each supplied argument into the complete expansion pattern.
A forwarded pack retains its ellipsis during deduction. The importer
can use the same [alias declaration](../tests/conformance/cases/modules/semantic-expand-deduce.cpp)
without the provider's source. When an expansion precedes another
argument, the [whole argument list](https://timsong-cpp.github.io/cppwp/n5050/temp.deduct.type#9)
is non-deduced. The [template name](../tests/conformance/cases/templates/nondeduced-expansion-nested.cpp)
and other function parameters can still provide deductions. A
[partial specialization](../tests/conformance/cases/templates/nondeduced-expansion-partial.cpp)
checks the deferred list after binding the remaining arguments.

A [deduced constant argument](https://timsong-cpp.github.io/cppwp/n5050/temp.deduct.type)
can supply deductions for its own declared type. For example, matching
`Box<V>` with `template<class T, T V>` can deduce both `T` and `V`.
This works for [references](../tests/conformance/cases/templates/deduce-constant-reference.cpp),
[pointers](../tests/conformance/cases/templates/deduce-constant-pointer.cpp)
and [homogeneous packs](../tests/conformance/cases/templates/deduce-constant-homogeneous.cpp).
The type inferred from an array bound is a fallback. An
[ordinary argument](../tests/conformance/cases/templates/deduce-constant-precedence.cpp)
takes priority even if it occurs later. Partial specializations check
[repeated arguments](../tests/conformance/cases/templates/deduce-constant-repeat.cpp)
and the result of a [dependent expression](../tests/conformance/cases/templates/deduce-constant-expression.cpp)
by type as well as value. Deductions involving more general placeholder
declarators and simultaneous pack expansions remain partial.

[Alias expansion](../src/front/alias_pattern.cpp) resolves the primary
template in the scope that supplied the template-id. Both deduction and
partial ordering use that identity. This distinguishes [bases with the
same class name](../tests/conformance/cases/templates/deduce-primary-qualified.cpp)
in different namespaces and recognizes a primary reached through a chain
of aliases.

[Partial ordering](../src/front/partial.cpp) retains a dependent
[`decltype` operand](../tests/conformance/cases/templates/partial-context-decltype.cpp)
or [qualified member type](../tests/conformance/cases/templates/partial-context-member.cpp)
when transforming a template into an argument. In the opposite direction
these contexts supply no bindings. A parameter occurring only in such a
context still needs a binding under
[temp.deduct.partial](https://timsong-cpp.github.io/cppwp/n5050/temp.deduct.partial).
In particular, candidates with parameters `(T, T)` and
`(T, decltype(T{} + T{}))` can be ordered even when substitution gives
the same type for both parameters of both specializations.

During [constraint satisfaction](../src/front/constraints.cpp), the
frontend tracks the template definition and its specialization arguments.
It diagnoses [cyclic satisfaction](../tests/conformance/cases/diagnostics/constraint-recursive-concept.cpp)
with `E.constraint.recursive`. Calls involving another overload or
[different arguments](../tests/conformance/cases/templates/constraint-recursive-levels.cpp)
can still satisfy the requirement.

An [ambiguous inherited name](../tests/conformance/cases/templates/requirement-lookup-type.cpp)
or an inaccessible base conversion can make a dependent requirement
false. This also applies to an invalid allocation expression, including
[an abstract allocated type](../tests/conformance/cases/templates/requirement-lookup-abstract.cpp).
The same lookup outside a dependent requirement still
[reports the ambiguity](../tests/conformance/cases/diagnostics/requirement-lookup-immediate.cpp).

[Substitution into a function signature](https://timsong-cpp.github.io/cppwp/n4950/temp.deduct.general)
can discard an overload when a dependent expression cannot be formed.
This includes [argument-dependent lookup](../tests/conformance/cases/templates/signature-adl.cpp),
missing members and calls to deleted functions. Errors originating in
a nested [function body](../tests/conformance/cases/diagnostics/signature-body.cpp),
class instantiation or [lambda](../tests/conformance/cases/diagnostics/signature-lambda.cpp)
remain diagnostics with instantiation context.

[Function template ordering](../src/front/partial.cpp) compares the original
parameter lists when deduction succeeds in both directions. A constraint
can break the tie only when the declarations correspond. This check
retains reference qualifiers and parameters omitted from the call. The
same rule applies to [deduction guides](../tests/conformance/cases/templates/order-correspond-guide.cpp).
For one [reversed operator](../tests/conformance/cases/templates/order-correspond-remap.cpp),
the deducible occurrences determine the permutation of template parameters
used to compare atomic constraints. The structural comparison still
has limited coverage of dependent expressions and function declarators.

## Namespace overloads

[Function lookup](../src/front/lookup.cpp) keeps the declarations found
at the first nonempty level together until the argument or target types
are known. During [unqualified lookup](https://eel.is/c++draft/basic.lookup.unqual)
a using-directive contributes at the enclosing scope that contains its
target. Qualified namespace lookup considers direct declarations in the
namespace and its inline set before following directives. Repeated paths
and cycles do not duplicate candidate functions.

The same grouping applies to [address selection](../tests/conformance/cases/language/lookup-set-address.cpp),
operators and [literal suffixes](../tests/conformance/cases/language/lookup-set-literal.cpp).
The frontend can still miss ambiguities involving a mix of function and
non-function names and declarations that change between a template
definition and its instantiation.

Inherited fields take precedence over outer variables and types in both
[expression lookup](../tests/conformance/cases/language/lookup-field-outer.cpp)
and [type classification](../tests/conformance/cases/language/lookup-field-directive.cpp).
Lookup selects the declaring subobject before checking access. This also
applies when the object comes from [a lambda capture](../tests/conformance/cases/language/lookup-field-nested.cpp).
A class using-declaration can [select a field](../tests/conformance/cases/language/lookup-field-using.cpp)
from one of several bases.

## Qualified member access

After resolving any [proxy arrow](../tests/conformance/cases/language/member-qualifier-proxy.cpp),
the [parser](../src/front/parser.cpp) searches the object's class
for the first component of a nested-name-specifier. If the search
finds no declaration, lookup continues in the surrounding scopes.
Subsequent components can name namespaces, aliases and specializations.
The terminal function name retains any explicit template arguments.

Under [temp.local](https://timsong-cpp.github.io/cppwp/n5050/temp.local),
injected names from [multiple specializations](../tests/conformance/cases/language/member-qualifier-distinct.cpp)
can identify one primary class template. Naming a specialization
selects a base. Using only the injected name as a type can still
be ambiguous. For a [repeated base](../tests/conformance/cases/language/member-qualifier-path.cpp)
the selected path determines both field offsets and implicit receiver
adjustments. Explicit qualification suppresses virtual dispatch,
including in an [explicit destructor call](../tests/conformance/cases/language/member-qualifier-destructor.cpp).

## Class and reference initialization

During [class copy-initialization](../tests/conformance/cases/initialization/copy-competition.cpp),
the frontend compares the first argument of a converting constructor
with the object argument of a conversion function. It rejects a second
user-defined conversion in this step. A deleted or inaccessible winner
still prevents initialization. When a conversion function returns a
glvalue, its [result directly initializes the destination](../tests/conformance/cases/initialization/copy-conversion-result.cpp).
For a reference, the compiler first looks for a [compatible lvalue](../tests/conformance/cases/initialization/reference-lvalue-priority.cpp)
before considering a converted temporary.

When deduction against the reference finds no viable conversion,
[indirect binding](../tests/conformance/cases/initialization/reference-conversion-rededuce.cpp)
tries copy-initialization of the corresponding value type. That can
change the deduced cv-qualification or permit array decay. The
[class case](../tests/conformance/cases/initialization/reference-conversion-indirect-class.cpp)
checks whether the hypothetical initialization would be valid. The
reference then binds to the conversion result under
[dcl.init.ref](https://timsong-cpp.github.io/cppwp/n5050/dcl.init.ref).
For the scalar case GCC 14 and cfcpp preserve the address of the
referent. MSVC 19.52 returns a different address and Clang 19 rejects
the initialization in C++23 mode.

Binding a [function reference](../tests/conformance/cases/initialization/function-reference-noexcept.cpp)
can discard `noexcept` while retaining the original address. The
[selected signature](../tests/conformance/cases/initialization/address-result-order.cpp)
also contributes to the conversion sequence when the argument names
an overload set. The default ranking follows [CWG 2815](https://cplusplus.github.io/CWG/issues/2815.html),
accepted as a defect report in November 2024. It treats loss of
`noexcept` on reference binding as a function pointer conversion.
The C++20 and C++23 modes apply this correction to the earlier
[N4861](https://timsong-cpp.github.io/cppwp/n4861/over.ics.ref) and
[N4950](https://timsong-cpp.github.io/cppwp/n4950/over.ics.ref) wording.
The [ranking](../tests/conformance/cases/initialization/function-reference-order.cpp)
and [ambiguity](../tests/conformance/cases/diagnostics/function-reference-equal-loss.cpp)
cases are counted under C++26. GCC 14, Clang 19 and MSVC 19.52 still
report ambiguity for the two reference overloads in C++23 mode.

The [construction and conversion traits](../src/front/traits.cpp)
probe the selected constructor in an unrelated context. They check
access, deleted copies and by-value parameter destruction. A
[default argument](../tests/conformance/cases/templates/trait-ctor-argument.cpp)
can make a call potentially throwing even if the function is declared
`noexcept`. The C++23 reference-from-temporary traits model a prvalue
for a non-reference source. The constructibility traits instead use
the value category of `declval`.

These checks cover a subset of overload resolution. Cases involving
several conversion templates, access through ambiguous base paths and
errors outside the immediate context of a trait still need separate
diagnostic and execution checks.

## Parenthesized aggregate initialization

Since C++20, a parenthesized initializer can supply one expression per
aggregate element. [Narrowing and element order](../tests/conformance/cases/initialization/paren-aggregate-order.cpp)
and [value-initialization of omitted elements](../tests/conformance/cases/initialization/paren-aggregate-default.cpp)
are tested separately. Only a braced list permits brace elision. A
nested braced argument still uses copy-list-initialization and can reject
an explicit constructor. The [array](../tests/conformance/cases/library/trait-array-elements.cpp)
and [aggregate](../tests/conformance/cases/library/trait-aggregate-elements.cpp)
construction traits inspect the same initialization expressions.

The lowering pass follows reference members through [nested braced aggregates
and arrays](../tests/conformance/cases/initialization/aggregate-nested-temporary.cpp).
A temporary bound directly to a [reference member by parentheses](../tests/conformance/cases/initialization/aggregate-paren-temporary.cpp)
is destroyed at the end of the full-expression. The test observes
destruction without reading the dangling reference. Static storage,
anonymous unions and multiple levels of mixed braced and parenthesized
initialization need additional lifetime checks.

For `T value({args...})` the parentheses supply [one braced argument](../tests/conformance/cases/initialization/paren-single-list.cpp).
Overload resolution considers implicit copy and move constructors together
with declared candidates before falling back to aggregate elements.
[List-initialization phase two](../tests/conformance/cases/diagnostics/list-second-phase-copy.cpp)
separately restricts user-defined conversions for the inner list.
For a [parenthesized aggregate member](../tests/conformance/cases/initialization/initializer-list-aggregate-lifetime.cpp),
the backing array of an initializer list dies at the full-expression.
One related lifetime question remains open in the implementation survey.
With `using L = std::initializer_list<Item>` and `L x({Item{1}})`,
cfcpp and Clang 19 destroy the element before the next statement,
while GCC 14 keeps it until scope exit. These observations use destructor
side effects only.

## Inherited constructors

[Constructor using-declarations](../src/front/inherited.cpp) record direct
base classes, including [base packs](../tests/conformance/cases/language/inherited-ctor-pack.cpp).
Overload resolution considers the original constructor and checks access
at the call site. The selected function supplies its default arguments and
template bindings. The other bases and members follow default construction
rules. The [argument order test](../tests/conformance/cases/language/inherited-ctor-order.cpp)
checks that argument evaluation precedes even an earlier base subobject.
Shared virtual bases have one initializer. Multiple distinct subobjects
on the selected paths trigger a diagnostic.

The [variadic case](../tests/conformance/cases/language/inherited-ctor-variadic.cpp)
passes an extra argument through a derived object with a nonzero base
offset. GCC 14 on Linux reports an unimplemented feature for that call.
In the [virtual base case](../tests/conformance/cases/language/inherited-ctor-virtual-argument.cpp)
Clang 19 evaluates a side effect in an omitted call. The expected result
follows [class.inhctor.init](https://timsong-cpp.github.io/cppwp/n5050/class.inhctor.init).
Access checks in dependent hierarchies still need broader coverage.

A [constructor constraint](../tests/conformance/cases/language/constructor-constraint-constexpr.cpp)
can call a constexpr member of the same class. Where a class has multiple
default constructors, [selection at class completion](../src/front/special.cpp)
determines which one supplies the exception specification and triviality
for type queries.

[Transfer constructors](../tests/conformance/cases/templates/transfer-constraint-copy-fallback.cpp)
and assignments retain their declarations even when a requirement
is false. This matters for the implicit copy, move and default
constructor rules. At class completion the front end checks constraint
satisfaction and compares eligible overloads of the same kind. The
[triviality check](../tests/conformance/cases/templates/transfer-constraint-copy-trivial-strong.cpp)
ignores a less constrained user-provided operation when a stronger one
has satisfied constraints. A [conditional exception specification](../tests/conformance/cases/modules/semantic-transfer-constraint-copy-unused-exception.cpp)
can remain unevaluated through import. A selected operation can affect
a [containing class](../tests/conformance/cases/templates/transfer-constraint-move-nested-trivial-throw.cpp)
even for a trivial defaulted member.

For a [class parameter pack](../tests/conformance/cases/templates/member-pack-order-matching.cpp),
the front end retains the written mapping in a trailing constraint
for ordering. Two mappings that happen to yield the same argument list
can still [leave a call ambiguous](../tests/conformance/cases/diagnostics/member-pack-order-empty.cpp).
The [fold comparison](../tests/conformance/cases/templates/member-pack-order-fold-assignment.cpp)
also checks the change to fold-expanded constraints in C++26.

The C++26 library preserves `constexpr` on deleted copies of
`optional`, `expected` and `variant` and on deleted copy assignments
of `pair` and `tuple`. The signatures are checked even for a disabled
overload. The transfer tests exercise a [reflected error](../tests/conformance/cases/library/reflection-transfer-unexpected.cpp),
a [change of alternative](../tests/conformance/cases/library/reflection-transfer-variant-switch.cpp)
and a [tuple tail](../tests/conformance/cases/library/reflection-transfer-tuple-tail.cpp)
during constant evaluation. The internal overload that selects a
variant alternative can also take a consteval-only argument.
See [consteval-only signatures](reflection.md#consteval-only-signatures)
for the rules applied during substitution and return type deduction.

## Class template argument deduction

The [guide collector](../src/front/guide.cpp) forms candidates for
constructors, user guides, aggregates and copies. An initializer
containing one specialization or a derived object skips the first
list-initialization phase. A [user guide](../tests/conformance/cases/templates/guide-copy-explicit.cpp)
can outrank the copy candidate. During deduction a class parameter in
`T&&` keeps its rvalue requirement. A constructor template parameter
can form a [forwarding reference](https://timsong-cpp.github.io/cppwp/n4950/temp.deduct.call).

Ordinary overloads and [deduction guides](../tests/conformance/cases/templates/guide-user-conversion-order.cpp)
share the comparison of user-defined conversion sequences. When both
use the same conversion function, its result can favor one parameter
through a better standard conversion. [List conversions](../tests/conformance/cases/initialization/overload-list-sequence.cpp)
to arrays and `initializer_list` retain an element of the worst rank so
that comparison can use its source type, pointer adjustment and
conversion function. For heterogeneous lists with several elements of
equal worst rank, the first such element is used. More complex ties
still need review.

For C++20 aliases and [C++23 inherited constructors](https://timsong-cpp.github.io/cppwp/n4950/over.match.class.deduct),
the [projection](../src/front/guide_projection.cpp) substitutes symbolic
arguments into a guide before ranking conversions. It matches the
resulting specialization back against the alias or base to recover the
template arguments. A base in the form `F<U, T, int>` fixes the last
parameter and reverses the order of the first two. The
[qualified using-declaration](../tests/conformance/cases/templates/guide-inherited-order.cpp)
and [nested class](../tests/conformance/cases/templates/guide-inherited-enclosing.cpp)
cases use inherited guides which GCC 14 omits from its candidate lists.

The feature-test values follow [N4950](https://timsong-cpp.github.io/cppwp/n4950/cpp.predefined)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/cpp.predefined).
The former still gives `201907L` for `__cpp_deduction_guides` and the latter
gives `202207L`. Projection now covers nontrivial trailing pack
expansions such as `Ts*...` and `Box<Ts>...` as well as dependent
nested types in alias guides; partial ordering of transformed
constraints still has limits.

## Structured bindings

The [frontend](../src/front/binding.cpp) evaluates an array initializer
once. A by-value binding initializes each element in order, including
elements of nested arrays. The form of the initializer selects copy or
direct initialization under
[N4861](https://timsong-cpp.github.io/cppwp/n4861/dcl.struct.bind).
The element loop [destroys a completed prefix](../tests/conformance/cases/language/binding-array-unwind.cpp)
if a constructor throws. All modes apply the
[CWG 2506](https://cplusplus.github.io/CWG/issues/2506.html) correction
to the array's top-level cv-qualification.

In [C++26](https://timsong-cpp.github.io/cppwp/n5050/dcl.struct.bind)
the hidden object and tuple element variables participate in checks for
`constexpr` and `constinit`. A structured binding condition tests the
object before calling any `get`. A [binding pack](../tests/conformance/cases/language/binding-pack-template.cpp)
requires a templated entity, including a generic lambda or an expansion
statement. Its name is introduced even for zero elements. The tests cover
selected scopes and instantiations. Pack expansion still depends on
token rewriting, with limits on nested patterns and dependent lookup.

## Expansion statements

In C++26, [`template for`](https://timsong-cpp.github.io/cppwp/n5050/stmt.expand)
instantiates the declaration and body in a fresh scope for each element.
The [frontend](../src/front/expansion.cpp) emits ordinary blocks so that
each iteration can have its own deduced types, local statics and cleanup
paths. A jump can leave the expansion. A [local label](../tests/conformance/cases/language/expand-label.cpp)
belongs to one instantiation, and a `continue` can target an enclosing loop.

* A [braced list](../tests/conformance/cases/language/expand-lifetime.cpp)
  evaluates each initializer immediately before its body. A return can
  therefore skip the remaining initializers.
* For a range, constant evaluation walks a copy of the iterator to the
  [sentinel](../tests/conformance/cases/language/expand-sentinel.cpp).
  An array wrapper can supply a fixed distance even when a
  [runtime factory](../tests/conformance/cases/language/expand-array-call.cpp)
  supplies the values. Each instantiation uses an offset from the original
  begin iterator. The index directly list-initializes
  `decltype(begin - begin)`, so an [explicit difference constructor](../tests/conformance/cases/language/expand-explicit-difference.cpp)
  can be selected and [narrowing](../tests/conformance/cases/diagnostics/expand-narrowing-difference.cpp)
  is diagnosed at the expansion. The subtraction is unevaluated.
  The current limit is 65,536 iterations and the evaluator
  also enforces its step and memory limits.
* Other objects use the [structured binding implementation](../src/front/binding.cpp),
  including built-in arrays, tuple accessors and record members.
  A [temporary](../tests/conformance/cases/language/expand-temporary.cpp)
  lives until the expansion finishes.

The implementation instantiates bodies on demand. For zero-iteration
expansions it checks misplaced `case`/`default` labels,
`[[fallthrough]]` without an inner `switch`, and missing qualified
namespace names, including those in [type aliases](../tests/conformance/cases/diagnostics/expand-empty-alias.cpp)
and switch conditions, including [qualified template names](../tests/conformance/cases/diagnostics/expand-empty-qualified-template.cpp).
Dependent uses of the expansion variable stay
uninstantiated. Enclosing `constexpr` local arrays, `std::array`,
self-referential aggregate defaults, enclosing-loop `break`/`continue`,
and generic lambdas are covered by tests.

## Implicit moves

In [C++20](https://timsong-cpp.github.io/cppwp/n4861/class.copy.elision)
the first overload resolution for an eligible operand treats it as an
rvalue. A deleted winner still wins. From
[C++23](https://timsong-cpp.github.io/cppwp/n4950/expr.prim.id.unqual)
the operand itself is an xvalue, including during return type deduction.
For `decltype(auto)`, a
[bare parameter](../tests/conformance/cases/language/move-eligible-plain-parameter.cpp)
still names its declared type. Parenthesizing the name exposes the
expression's value category.

The same eligibility test applies to
[`co_return`](../tests/conformance/cases/language/move-eligible-coro-class.cpp)
and `throw`. An enclosing
[try block](../tests/conformance/cases/language/move-eligible-throw-try-nested.cpp)
limits which locals a throw can move from. The additional
[C++26 copy check](https://timsong-cpp.github.io/cppwp/n5050/except.throw)
uses a const lvalue in an unrelated access context.

## Named reference casts

The [cast checker](../src/front/cast.cpp) handles
[const_cast](https://timsong-cpp.github.io/cppwp/n4950/expr.const.cast)
and [reinterpret_cast](https://timsong-cpp.github.io/cppwp/n4950/expr.reinterpret.cast)
separately from explicit conversions. References retain the address of
the operand, including [bases at a nonzero offset](../tests/conformance/cases/language/reinterpret-pointer.cpp).
A qualification cast preserves array bounds and the class of a member
pointer. A cast to an rvalue reference can materialize a class or array
temporary. A reinterpretation checks each level of qualification and
preserves the bits of object, function and member pointers. The
[Microsoft profile](windows.md) diagnoses casts between different
member pointer representations. Conversion to an integer
requires at least the pointer width.

The evaluator checks for a reinterpretation at the point of execution.
[Untaken paths](../tests/conformance/cases/language/reinterpret-skipped.cpp)
can therefore occur in a constant expression. Runtime aliasing and
lifetime rules still need broader diagnostics, especially for accesses
through a reinterpreted pointer.

## Discarded values and default arguments

The [expression lowering pass](../src/front/lower_expr.cpp) preserves
side effects and temporary lifetimes when discarding an expression.
This includes conversions to `void`, the left operand of built-in comma,
and a [loop iteration expression](../tests/conformance/cases/language/discard-step.cpp).
The [volatile read rule](https://timsong-cpp.github.io/cppwp/n5050/expr.context)
depends on the form of a glvalue. For example, a discarded subscript
on an array reads a volatile element, whereas a call returning a volatile
reference can discard that reference without loading its referent.

[Default arguments](https://timsong-cpp.github.io/cppwp/n5050/dcl.fct.default)
accumulate across declarations in a single scope. Each block keeps its
own parameter list for [overload resolution](../tests/conformance/cases/language/block-default-overload.cpp)
and evaluation of omitted arguments. The function retains its linkage
and [address](../tests/conformance/cases/language/block-default-address.cpp).
An unqualified call can therefore see different defaults from a qualified
call in the same expression.

The [initializer check](../src/front/member_init.cpp) resolves default
argument conversions at the declaration, including access and deletion.
It records requests for runtime template bodies with the checked
expression. An omitted argument activates the requests at its use,
including across [redeclarations](../tests/conformance/cases/templates/argument-demand-redeclaration.cpp).
This lets a declaration mention an [opaque pointee](../tests/conformance/cases/templates/argument-demand-opaque.cpp)
without instantiating its handle's constructor body. An
[actual call](../tests/conformance/cases/diagnostics/argument-demand-required.cpp)
still diagnoses a missing member. Deduced return types and constant
evaluation can require a definition during the initial check.

After [CWG 2346](https://cplusplus.github.io/CWG/issues/2346.html),
the restriction on enclosing variables concerns odr-use of
[local entities](https://timsong-cpp.github.io/cppwp/n5050/basic.pre).
This permits [static and thread storage](../tests/conformance/cases/language/local-default-static.cpp)
and [reads of usable constant values](../tests/conformance/cases/language/local-default-constant.cpp).
Binding a [reference](../tests/conformance/cases/diagnostics/local-default-bind.cpp)
to an automatic object can still require its identity. This check covers
the expression tree retained after parsing and conversion, including
[nested and captureless lambdas](../tests/conformance/cases/diagnostics/local-default-nested-lambda.cpp)
while keeping lambda-local bindings, static storage, and usable constant
values valid.

## Static assertion messages

In C++26, [a static assertion](https://timsong-cpp.github.io/cppwp/n5050/dcl.pre)
can use an object such as a string view as its message. A successful
assertion checks the calls to `size()` and `data()` and their implicit
conversions without evaluating them. On failure the constant evaluator
copies exactly the requested number of code units while the temporary
message and its allocations are still alive. It then runs the cleanups.

The implementation limit for a generated message is 1,000,000 bytes.
Diagnostics retain UTF-8 text, render an embedded null as `\0` and escape
invalid bytes as `\xHH`. The [diagnostic tests](../tests/frontend.py)
check the complete JSON message, including a substring without a trailing
null and a message computed during template instantiation.

## Unknown references in constant evaluation

Starting with C++23, as specified in [N4950 expr.const paragraph 8](https://timsong-cpp.github.io/cppwp/n4950/expr.const#8), a single object identity is reserved for external references during one evaluation. It is permissible to pass references, obtain known array bounds, and invoke non-virtual members that do not read object state. The interpreter does not construct values for these objects, nor does it conclude that two arguments do not alias based on the different addresses of two temporary storage locations. The C++20 mode retains the reference restrictions from [N4861 expr.const paragraph 5](https://timsong-cpp.github.io/cppwp/n4861/expr.const#5), while still allowing the passing of local arrays that do not read values.

* [Array length](../tests/conformance/cases/language/unknown-reference-bound.cpp) and[multi-dimensional arrays](../tests/conformance/cases/language/unknown-reference-nested.cpp) are determined by type evaluation.
* [Reading runtime values](../tests/conformance/cases/diagnostics/unknown-reference-pass.cpp), [virtual calls dependent on unknown dynamic types](../tests/conformance/cases/diagnostics/unknown-reference-virtual.cpp), and [allowing unknown references to escape](../tests/conformance/cases/diagnostics/unknown-reference-escape.cpp) must be diagnosed.
* [Unprovable address comparison](../tests/conformance/cases/diagnostics/unknown-reference-compare.cpp) cross-checks instructions in the callee against the call site. [Unknown-bound array references](../tests/conformance/cases/language/unknown-reference-unknown-bound.cpp) permit element-0 identity checks while rejecting non-zero pointer arithmetic, [partial `this` usage](../tests/conformance/cases/language/unknown-reference-partial-this.cpp) covers base subobject calls and identity checks for both implicit and explicit object parameters, and [overlapping subobjects](../tests/conformance/cases/language/unknown-reference-overlap.cpp) preserve known address equality for `[[no_unique_address]]` and empty base members while rejecting unprovable comparisons between distinct unknown parameters.

## Template template parameters

C++26 accepts a variable template with `template<class> auto V` and a
concept with `template<class> concept C`. The
[matcher](../src/front/match.cpp) checks the kind recursively and compares
constraints on the two template heads as specified in
[temp.arg.template](https://timsong-cpp.github.io/cppwp/n5050/temp.arg.template).
Ordinary specialization selection then applies to each use. A
[reflection of the parameter](../tests/conformance/cases/templates/template-param-reflect-arguments.cpp)
identifies the supplied template.

When forming a template-id through a parameter, the frontend binds its
arguments against the parameter's own head first. This checks constraints
and resolves [inner defaults](https://timsong-cpp.github.io/cppwp/n5050/temp.param)
at the declaration that is in scope, including in
[out-of-class definitions](../tests/conformance/cases/templates/template-param-default-member.cpp).
For a constant parameter such as `template<long long> class P` supplied
with a `template<auto>` argument, cfcpp passes the
[converted value](../tests/conformance/cases/templates/template-param-constant-deduce-class.cpp)
to placeholder deduction. GCC 14 and Clang 19 differ on this example.
The matcher also normalizes multi-token integer synonyms, top-level
cv-qualifiers, type aliases, and positional dependent parameter types
across [template template arguments](../tests/conformance/cases/templates/template-param-constant-equiv.cpp).

Across all three editions, [atomic constraint identity](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.atomic)
uses the argument mapping of the declaration. A [variadic alias](../tests/conformance/cases/templates/constraint-pack-alias.cpp)
can combine fixed arguments and an expansion of unknown length.
Each ellipsis selects its own elements. A [nested expansion](../tests/conformance/cases/templates/constraint-pack-nested.cpp)
still sees the full pack. A [concrete call](../tests/conformance/cases/diagnostics/constraint-pack-concrete.cpp)
cannot make a named pack equivalent to a list of fixed types.
The normalizer can pair packs with matching expansion positions. It
does not infer the relative lengths of unrelated symbolic expansions.

A [member alias](../tests/conformance/cases/modules/semantic-member-map-alias-chain.cpp)
keeps the position of the enclosing parameter across a semantic module
import. In `typedef T R, *Q`, only `Q` adds a pointer. Conversely,
in [`using Q = T*; Q *a, b;`](../tests/conformance/cases/modules/semantic-member-type-pointer-list.cpp)
the shared type of both declarators already has one pointer layer.
The [type reader](../src/front/dependent.cpp) applies cv-qualification
and reference collapsing to that shared type before adding the declarator
layers.

For [constraint mappings](../src/front/redeclaration.cpp), an alias
preserves the position at which a declarator would supply a name.
With `using A = T[4]`, the argument `A*` denotes `T(*)[4]`. Likewise a
pointer to an alias for a function keeps its parameter types, return
type and exception specification. The enclosing class contributes its
own template arguments, including the [partial specialization pattern](../tests/conformance/cases/templates/constraint-current-partial.cpp).
`X<T,U>::P` and `X<U,T>::P` can have different mappings even when a
caller supplies the same type twice. For a [typedef with several
declarators](../tests/conformance/cases/templates/constraint-member-pack-list-callback.cpp)
the parser keeps the original pack between declaration boundaries before
expansion. This also works when the pack has no elements. Strict semantic
module import still has limits for callbacks and qualified member types.

For a declaration `static constexpr int Q = N;` in a class template,
[the name of the member](../tests/conformance/cases/diagnostics/constraint-static-parameter.cpp)
and the constant parameter `N` denote different entities. Neither becomes
a literal when ordering overloads. When `N` has type `int`, both
`sizeof(Q)` and [`sizeof(N + 1)`](../tests/conformance/cases/templates/constraint-measure-sum.cpp)
can supply fixed sizes. With a [placeholder parameter](../tests/conformance/cases/diagnostics/constraint-measure-placeholder.cpp)
the type of `N` depends on the argument. The normalizer handles fixed
scalar arithmetic, with limits for dependent calls and complex casts.
The [module image](../tests/conformance/cases/modules/semantic-static-constraint-lookup.cpp)
records the member reference separately from a reference to `::Q`.
Satisfaction looks up the member in the specialization being used.

The closure type of a [lambda in a class template](../tests/conformance/cases/diagnostics/constraint-closure-bare.cpp)
depends on its enclosing class even if the lambda returns a literal.
Calling a [namespace closure](../tests/conformance/cases/templates/constraint-closure-global.cpp)
with fixed arguments can supply a constant instead. Imported generic
lambdas preserve the template parameters of each [nested call operator](../tests/conformance/cases/modules/semantic-projected-mixed-heads.cpp).
An array type supplied by an earlier concept default can determine the
[default value of a later parameter](../tests/conformance/cases/modules/semantic-projected-value-default.cpp).
With a dependent element type, the [size query](../tests/conformance/cases/diagnostics/module-projected-dependent-array.cpp)
remains dependent during ordering.

For C++26 [constraint normalization](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.normal),
the [ordering pass](../src/front/order.cpp) substitutes a known concept
before comparing its atomic constraints. A [forwarded argument](../tests/conformance/cases/templates/constraint-concept-argument.cpp)
retains the original concept's identity. [Defaults](../tests/conformance/cases/templates/constraint-concept-default.cpp)
use the declaring scope. Logical folds over a [known concept pack](../tests/conformance/cases/templates/constraint-concept-pack.cpp)
normalize the elements individually and keep a binary initializer separate.
For [logical fold satisfaction](../tests/conformance/cases/templates/constraint-fold-satisfaction.cpp),
the C++20 and C++23 paths treat the entire fold as one
[atomic constraint](https://timsong-cpp.github.io/cppwp/n4950/temp.constr.normal).
The C++26 path follows [elementwise substitution](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.fold)
in pack order, stopping on the first decisive result. The
[standalone module test](../tests/conformance/cases/modules/semantic-fold-satisfaction.cpp)
checks both binary initializer positions and nested conjunctions.
GCC 14 accepts the full C++23 source test. Clang 19 rejects the two
expressions containing a later integer operand, although the built-in
logical operation in the two-element fold has type `bool`.

A constraint that still contains a [concept-dependent constraint](../tests/conformance/cases/diagnostics/constraint-concept-dependent.cpp)
is ineligible for subsumption under [partial ordering](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.order).
The front end rejects [mixing a concept and a type pack](../tests/conformance/cases/diagnostics/constraint-fold-mixed-types.cpp)
or [a concept and a constant pack](../tests/conformance/cases/diagnostics/constraint-fold-mixed-values.cpp)
in the same logical constraint fold, even for an unused declaration.
The [positive cases](../tests/conformance/cases/templates/constraint-fold-distinct.cpp)
cover inner expansions, pack size queries, separate folds and ordinary
expressions. Comparisons involving a dependent concept on just one side,
packs in more complex nested requirements and invalid mappings still
need further coverage.

## Class template instantiation

A [constant template argument](../tests/conformance/cases/language/template-constant-requirement.cpp)
can require a constexpr definition inside an unevaluated operand. Binding
the argument retains the lexical context, including the implicit object,
and evaluates each value in a [pack](../tests/conformance/cases/language/template-constant-pack-unevaluated.cpp).
A nested class template keeps its enclosing class for member lookup.
Its [hidden friends](../tests/conformance/cases/language/nested-template-adl.cpp)
participate in argument-dependent lookup in the enclosing namespace.

The frontend handles the [class template name and definition](../src/front/deduction.cpp) separately. After binding the class template arguments, it retains a type usable for name comparison, deduction, and pointer formation. When it needs to compute a layout, resolve members, determine base conversions, look up hidden friends, or test polymorphism, it uses the definitions and specializations visible at that point. With only a forward declaration available, it retains the original type for later completion. Template parameters match by position, so definitions may rename them. Immediate checking of explicit specializations, two-phase lookup, inter-translation-unit instantiation points, and the ordering of multiple specializations still need work.

[Positive example](../tests/conformance/cases/language/template-demand-partial.cpp)introduces a partial specialization between the alias and the object definition. [Negative example](../tests/conformance/cases/diagnostics/template-demand-access.cpp)requires member access to trigger a static assertion in the class. [RTTI contrast](edg.md#class-template-instantiation-timing-and-rtti)additionally verifies the instantiation timing relied upon by polymorphism queries.

[Out-of-class member definitions](../src/front/member_definition.cpp)store the mapping between the owning class template and the parameter names at the point of definition, matching either the primary template or a partial specialization. Both completed class specializations and specializations completed later can see the definition. The frontend parses them only when a function body or static data member definition is required. For example, [taking the size of a static member](../tests/conformance/cases/language/template-member-static-sizeof.cpp)does not require instantiating the initialization expression of that member. For [empty expression packs](../tests/conformance/cases/language/pack-init-scalar.cpp), the frontend preserves the original purpose of the parentheses to avoid misinterpreting objects as function declarations during instantiation.

A member function's [default argument](../tests/conformance/cases/language/class-default-self.cpp)
is a [complete-class context](https://timsong-cpp.github.io/cppwp/n4950/class.mem.general).
The [parser](../src/front/record.cpp) records the parameter scope, then
completes each surrounding class scope as the closing braces are reached.
This permits references to a [later alias](../tests/conformance/cases/language/class-default-alias.cpp)
or the [enclosing class layout](../tests/conformance/cases/language/class-default-nested.cpp).
An unused default on an ordinary declaration still undergoes checking.
A [dependent default](../tests/conformance/cases/templates/class-default-specialization.cpp)
is instantiated when a call omits the argument.

The [definition check](../src/front/template_lookup.cpp) distinguishes
the injected name `X` from the template in [`N::X::P`](../tests/conformance/cases/diagnostics/definition-missing-qualifier.cpp).
In a primary template definition, a [fixed specialization](../tests/conformance/cases/diagnostics/definition-qualified-alias.cpp)
can still be incomplete. Pointers and references can name the type.
Member lookup, object fields, array elements and size queries often need
a definition. The check asks the specialization selector about an earlier
[partial specialization](../tests/conformance/cases/templates/definition-matching-order.cpp),
including its [constraints](../tests/conformance/cases/diagnostics/definition-unsatisfied.cpp).
It tracks simple local aliases and complete-class contexts in nested scopes.
Dependent arguments and more complex declarators can still defer errors.

For a nested class inside `X<T>`, unqualified lookup can encounter
[a nearer class named `X`](../tests/conformance/cases/templates/nested-injected-qualified.cpp)
before the enclosing injected name. Lookup of the qualifier in `X::q`
can pass a [field](../tests/conformance/cases/templates/nested-injected-field-qualifier.cpp)
or [function](../tests/conformance/cases/templates/nested-injected-method-qualifier.cpp)
with that spelling. Ordinary expression lookup can still find the field.

[Class template friends](../tests/conformance/cases/templates/qualified-friend-renamed-constraint.cpp)
can name a namespace primary through a qualifier. The frontend compares
the parameters, class key and leading constraint. An unqualified grant can
introduce a [hidden primary](../tests/conformance/cases/diagnostics/unbound-friend-lookup.cpp).
A matching namespace declaration makes it visible and preserves existing
access grants. Matching still needs work for more complex constraints
and cross-module redeclarations.

The [class completion limit](../src/front/deduction.cpp) follows nested
member type queries across parsers. A pointer to an [unused specialization](../tests/conformance/cases/templates/completion-chain-unused.cpp)
does not force completion. Independent chains can reuse a
[completed suffix](../tests/conformance/cases/templates/completion-chain-suffix.cpp).
When a data member triggers a virtual definition that needs the
[enclosing class](../tests/conformance/cases/language/virtual-owner-field-value.cpp),
its body waits until the enclosing members and layout are available.

A [written exception specification](../tests/conformance/cases/language/comparison-except-written-false.cpp)
survives defaulting. Inferred equality considers the contextual conversion
of a subcomparison to `bool` and [destruction of a temporary](../tests/conformance/cases/language/comparison-except-proxy-destructor.cpp).
For `noexcept(expr)` and `explicit(expr)` specifiers the frontend checks
the conversion sequence and the actual constant, including a
[user-defined conversion](../tests/conformance/cases/templates/constant-spec-conversion-bool.cpp).
These checks have been exercised on a selection of overloads and special
members. They do not establish complete support for constant evaluation.

The [C++20 draft](https://timsong-cpp.github.io/cppwp/n4861/class.mem#6)
lists a default function argument as a complete-class context.
[C++23](https://timsong-cpp.github.io/cppwp/n4950/class.mem.general#7)
adds default template arguments and
[C++26](https://timsong-cpp.github.io/cppwp/n5050/class.mem.general#10)
also lists function contract specifiers. A [template default](../tests/conformance/cases/templates/definition-default-type.cpp)
can now use the definition of another specialization in the later modes.
This does not extend to the [next parameter type](../tests/conformance/cases/diagnostics/definition-default-parameter-type.cpp).
Checking later declarations referenced by dependent defaults in C++20
and detecting cycles in unused member initializers remain incomplete.

Within a class template, the definition of `inline static` members can also be deferred. The frontend numbers member declarations and uses the declaration point to qualify the lookup scope for in-class static initializers. Out-of-class definitions may refer to previously declared nested types, static members, and member function templates. The [default initializer](../tests/conformance/cases/language/template-definition-default-initializer.cpp) of non-static data members is a complete-class context and can use later declarations. See also [in-class integer constants](../tests/conformance/cases/language/template-definition-integral-definition.cpp) and [conversion function templates](../tests/conformance/cases/language/template-definition-conversion-two-heads.cpp).

Out-of-class definitions remain to be refined, encompassing all early diagnostics for uninstantiated templates, complex constraint equivalence, explicit instantiation, and definition reachability across translation units.

When generating a [constructor deduction guide](../src/front/deduction.cpp), the frontend expands injected class names and member aliases pointing to the current specialization within the parameters into their complete types, such as `X<T>` in `X(const X&, U)`. A [guide taking the injected name](../tests/conformance/cases/language/guide-injected-default.cpp) can therefore recover non-default arguments from the source object. Deduction guides share the same reference binding and standard conversion rank determinations as function overloads. For instance, when both pass-by-value and const reference are viable, identical conversion ranks may result in [ambiguity](../tests/conformance/cases/diagnostics/guide-injected-value-binding.cpp). Further validation is required for deduction involving template template arguments, inheriting constructors, and dependent qualified names.

Implicit deduction guides check the class constraints first. They can use
[member aliases in the constructor template head](../tests/conformance/cases/language/guide-ctor-alias-head.cpp)
and [parameter names in trailing constraints](../tests/conformance/cases/language/guide-ctor-parameter.cpp).
A [static bound](../tests/conformance/cases/language/guide-ctor-private-constant.cpp)
in a constructor parameter is checked after deduction of the class
arguments. Dependent access through inherited members and the timing of
class instantiation during substitution still need verification.

Aggregate deduction uses the members selected by the initializer.
[Designators](../tests/conformance/cases/language/ctad-aggregate-designated.cpp)
can skip earlier members, and
[member attributes](../tests/conformance/cases/language/ctad-aggregate-attribute.cpp)
stay on the original declarations. It also covers direct public
non-virtual [base classes](../tests/conformance/cases/language/ctad-aggregate-base.cpp),
[array members](../tests/conformance/cases/language/ctad-aggregate-array.cpp)
bound by reference to const array, and
[brace elision](../tests/conformance/cases/language/ctad-aggregate-elision.cpp)
for aggregate bases and fixed-bound array members, while rejecting
non-aggregate private, protected, or virtual bases.

When instantiating the layout of a class, the declaration of a non-virtual destructor is retained. `sizeof` Operations such as checking [whether a destructor expression is valid](../tests/conformance/cases/language/destructor-demand-requirement.cpp) may be performed without using the function body. When actually destroying local objects, parameters, temporaries, and their subobjects, the [frontend](../src/front/special.cpp) instantiates the function body on demand, using their respective access contexts. This allows defining [members of an outer class that depend on it before it is complete](../tests/conformance/cases/language/destructor-demand-recursive-size.cpp). For an anonymous union, if the user-provided constructor does not specify a member and none of the members have default initializers, the union remains with no active member.

Destructor instantiation also covers [conversions during reference binding](../tests/conformance/cases/language/destructor-use-argument.cpp), [initializer-list backing arrays](../tests/conformance/cases/language/destructor-use-backing-array.cpp), [virtual destruction through a base pointer](../tests/conformance/cases/language/destructor-use-virtual-implicit.cpp), and [rollback after construction failure](../tests/conformance/cases/language/destructor-use-member-unwind.cpp). A non-delegating constructor must clean up completed subobjects. If a [delegating constructor](../tests/conformance/cases/language/destructor-use-delegating-unwind.cpp) throws after the target constructor completes, it cleans up the complete object. [Scalar new](../tests/conformance/cases/language/destructor-demand-scalar-new.cpp) may construct an object without instantiating the body of its nonvirtual destructor.

A [scalar delete](../tests/conformance/cases/language/class-new-virtual-secondary.cpp)
through a secondary base supplies the complete address and dynamic size.
An [explicit destructor call](../tests/conformance/cases/language/class-new-virtual-explicit.cpp)
does not deallocate. If a destructor exits via an exception,
[the selected deallocation function still runs](https://timsong-cpp.github.io/cppwp/n5050/expr.delete).
In the [throwing case](../tests/conformance/cases/language/class-new-virtual-unwind.cpp),
the base destructor and deallocator together record 3 on the VM, both
Windows targets, GCC 14 and Clang 19. MSVC 19.52 with `/EHsc` recorded
2 in a C++20 control, from the base destructor alone.

A constructor function try block covers the initializer list. Its handler
runs after cleanup of [completed members](../tests/conformance/cases/language/ctor-try-members.cpp)
and [partially constructed arrays](../tests/conformance/cases/language/ctor-try-partial-array.cpp).
A destructor function try block also protects [member destruction](../tests/conformance/cases/language/dtor-try-member.cpp),
including after a return from the body. The handler rethrows on
fallthrough. A [destructor handler](../tests/conformance/cases/language/dtor-try-return.cpp)
may return, while a [constructor handler](../tests/conformance/cases/diagnostics/ctor-try-return.cpp)
cannot. See the [edition comparisons](standards.md#constructor-and-destructor-function-try-blocks).

## Error codes and error categories

[`<system_error>`](../lib/c++/include/system_error) provides `error_code`, `error_condition`, two standard categories, enumeration customization, comparison, hashing, and `system_error`. Custom error categories can override two `equivalent` overloads. Comparisons between error codes and conditions query the categories on both sides in sequence. `generic_category()` and `system_category()` each use static objects within inline functions, and [cross-translation unit tests](../tests/conformance/cases/library/error-code-translation.cpp) verify their addresses and error code comparisons.

`errc` uses the [errno numbers for each target](../lib/c++/include/cerrno).
The system category maps zero and recognized native errors to generic
conditions. Unmapped values retain their system category. On Windows,
[Win32 and Winsock codes](windows.md#system-errors) have their own mapping
to UCRT conditions. Hosted Windows targets obtain system messages from
`FormatMessageW` and generic messages from `strerror`. Other native targets
use `strerror` for both. The virtual machine provides English descriptions
for common numbers and fallback text with the number for other values.
Diagnostic text varies with the runtime environment. Error code stream
output covers narrow character streams.

## Source location

The `current()` of [`std::source_location`](../lib/c++/include/source_location) uses the presumed file name and line number after preprocessing. The column for an explicit call is the position of the left parenthesis, with the first column being 1. Macro expansions use the expansion location. Inside a function, the function name is used without the outer scope; outside a function, an empty string is used. For default construction, the line and column are zero, and both strings are empty.

When referring to default arguments, the [frontend](../src/front/source_location.cpp) retains the name lookup results from the declaration and rebinds the `current()` that appear directly within them. Default member initializers use the location of the definition of the selected constructor or the location of aggregate initialization. `current()` called from other function bodies retain the location within that function. Implicitly generated default constructors use the location of the class definition.

The [stacktrace and debugging guide](stacktrace.md) covers C++23 call
site capture, allocator failure, thread and coroutine behavior, and the
C++26 breakpoint instructions.

## Conformance requirements

Standard diagnostic rules, non-well-formed programs requiring no diagnostics, implementation-defined behavior, unspecified behavior, undefined behavior, and C++26 error behavior should be handled separately. Tests do not determine expectations solely based on the results of a specific host compiler, nor do they specify portable native execution output for programs with undefined behavior. The criteria for determining check modes are detailed in the [VM documentation](vm.md).

A complete implementation of the language and libraries must fulfill the specification and observable behavior item by item, including ABI and runtime environment conditions. Even if a finite sample passes entirely, it cannot prove that the implementation is correct for any arbitrary legal input. The current project still has clearly unimplemented capabilities and cannot be used as proof of full conformance or for production toolchain certification.

## Range-based for and list deduction

[Range-based for](https://timsong-cpp.github.io/cppwp/n4950/stmt.ranged)
accepts an init-statement and a braced range. The hidden range binds
before lookup of the accessors. Arrays use their bounds. For a class,
lookup uses members if both names are present and argument-dependent
lookup otherwise. The [lookup test](../tests/conformance/cases/language/range-for-adl.cpp)
places deleted functions outside the associated namespace.

From C++23, temporaries of the range initializer that would have been
destroyed at the end of the full-expression live through the loop. This
does not extend the lifetime of a by-value function parameter. Tests
observe [destruction order](../tests/conformance/cases/language/range-for-lifetime-order.cpp),
[break](../tests/conformance/cases/language/range-for-lifetime.cpp)
and the [C++20 boundary](../tests/conformance/cases/language/range-for-lifetime-old.cpp).

Copy-list deduction of `auto` forms `std::initializer_list<U>` when the
elements agree on U. Direct-list deduction uses the single expression.
Static lists use separate backing storage, including [local statics with
nontrivial elements](../tests/conformance/cases/language/range-for-static.cpp).
Run `make conformance TEST_FLAGS='--strict --filter "/range-for-"'` to
check the supported combinations. More involved lifetime extensions,
nested list members and all template lookup cases still need verification.

## Floating-point literals

The [literal parser](../src/front/expr.cpp) recognizes decimal and
hexadecimal significands, checks separators within each digit sequence
and requires a binary exponent for a hexadecimal floating-point literal.
A raw literal operator receives the original spelling with its separators.

The compiler converts literals directly to the destination precision
using the host C library in its initial rounding mode. The tested Linux
host rounds to nearest with ties to even. A range indication from the
host can accompany an inexact subnormal or a value rounded to zero. The
parser keeps finite conversions and diagnoses overflow to infinity.
The [boundary test](../tests/conformance/cases/language/literal-subnormal.cpp)
includes a decimal input whose result would change if converted to
binary64 before rounding to binary32.

### Floating-point limits

[`<cfloat>`](../lib/c++/include/cfloat) and `<float.h>` expose the
[precision and range](../tests/conformance/cases/library/cfloat-long-double.cpp)
of all three standard floating-point types. The `LDBL_*` floating constants
have type `long double`. Their values match the binary64 arithmetic used
by the compiler, including on targets reserving 16 bytes for storage.
The [rounding test](../tests/conformance/cases/library/fenv-hold.cpp)
checks `FLT_ROUNDS` against changes to the floating-point environment.

In [C++26](https://timsong-cpp.github.io/cppwp/n5050/support.limits#cfloat.syn),
`<cfloat>` also provides [special values](../tests/conformance/cases/library/cfloat-special.cpp)
including the three signaling NaNs. `<cmath>` supplies `INFINITY` and
`NAN` in every edition. The
[deprecated macros](https://timsong-cpp.github.io/cppwp/n5050/depr.c.macros)
for subnormal support and decimal precision remain available.

### Fixed-width floating-point types

In C++23 and C++26, [`<stdfloat>`](../lib/c++/include/stdfloat)
provides two [extended types](https://timsong-cpp.github.io/cppwp/n5050/basic.extended.fp).
They have independent type identities, overloads and template arguments.
The [literal suffixes](https://timsong-cpp.github.io/cppwp/n5050/lex.fcon)
require a floating-point literal.

| Type | Suffixes | Predefined macro | CFIR type | Equal rank |
| --- | --- | --- | --- | --- |
| `std::float32_t` | `f32`, `F32` | `__STDCPP_FLOAT32_T__` | `f32` | `float` |
| `std::float64_t` | `f64`, `F64` | `__STDCPP_FLOAT64_T__` | `f64` | `double` |

The [rank rules](https://timsong-cpp.github.io/cppwp/n5050/conv.rank)
give each extended type a higher subrank than its standard counterpart.
For example, adding `1.f32` and `1.f` yields `std::float32_t`. Passing
`1.f32` to an ellipsis retains its type. Only `float` promotes to
`double`. When either type is extended, a conversion to a lower
floating-point rank requires an [explicit cast](https://timsong-cpp.github.io/cppwp/n4950/conv.double).
Overload resolution [compares equal-rank conversions](https://timsong-cpp.github.io/cppwp/n5050/over.ics.rank)
in both directions, including conversions of a class to a scalar.

The [stream extractor](../lib/c++/include/istream) reads through the
locale facet for the standard type of equal rank. Formatting uses a
handle for an extended argument and a formatter for its precision.
The exact parser and differential formatter tests accept `--extended`.

~~~sh
python3 tests/charconv_exact.py --extended --count 512
python3 tests/float_diff.py --extended --count 8192
~~~

The current long double model uses binary64. The optional binary16,
bfloat16 and binary128 types and host-independent literal conversion
remain open.

## Returned references to temporaries

In C++26, the frontend diagnoses [return statements](https://timsong-cpp.github.io/cppwp/n5050/stmt.return)
that bind a returned reference directly to a materialized temporary,
class or array temporary, non-reference subobject, pointer-to-member
access, or conditional/comma branch yielding one with
`E.return.temporary` (P2748R5). C++20 and C++23 modes continue to
accept those declarations.
