# Frontend semantic architecture

The frontend keeps canonical types and declarations in
[Context](../src/front/ast.hpp). Parser scopes still hold local bindings.
These are the current migration boundaries and the checks used to move
one query at a time. The [inventory](../tests/conformance/requirements.toml)
records which parts have fixtures in each dialect.

## Start with a name use

Keep each declaration's source site separate from the entity that
redeclarations denote. A lookup should report the declarations it found
and how it reached them. A later decision can use the same evidence to
explain either a chosen declaration or a rejection.

| Question | Evidence to retain |
|---|---|
| Identity | Entity, declaring scope, redeclaration chain, template arguments and local declaration site |
| Visibility | Lookup point, scope chain, name hiding, using-declarations and active directives |
| Reachability | The imports and re-exports that make a declaration available to semantic analysis |
| Ownership | Translation unit, module attachment and linkage |
| Accessibility | Access context, declaring class and base path used by the selected operation |

[Namespace search](../src/front/lookup.cpp) now shares traversal between
ordinary uses and overload lookup. The frontend compares the resulting
variable and type identities at ordinary uses. In the [regression](../tests/frontend.py)
`test_namespace_lookup_identity`, two distinct declarations of `x`
produce `E.lookup.ambiguous`. Two paths to the same object work, and
functions remain available for overload resolution.

A qualifier and a destructor name constrain what lookup can find.
[Type-only lookup](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.qual)
filters objects and functions while searching each scope. The same
filter applies to the direct result of a namespace search and to names
introduced by a using-directive. A [local variable](../tests/conformance/cases/language/lookup-typeonly-local.cpp)
can still supply the value in an expression that also uses the hidden
alias as a qualifier. [Distinct types](../tests/conformance/cases/diagnostics/lookup-typeonly-ambiguous.cpp)
remain ambiguous.

For a destructor template-id, the [lexical alias](../tests/conformance/cases/language/lookup-typeonly-alternative.cpp)
can name the receiver when the member template cannot accept the
arguments. This follows the interpretation in [basic.lookup.qual]/4
that one successful lookup can identify the type. In C++23 mode
MSVC 19.52, GCC 14 and Clang 19 rejected this example. Keep that
difference visible when comparing reference results.

For [dependent calls](standards.md#dependent-calls),
the saved template tokens carry a declaration sequence number. Nested
replay keeps the original number. Ordinary lookup checks it both when
selecting a scope and when forming the overload set. Redeclarations and
cached specializations keep the first declaration's number. Namespace
using declarations and directives record when a path became visible.
Qualified namespace calls and address selection apply the same limit,
including when lookup follows a using-directive. Class members have
their own declaration order. A substituted class qualifier can therefore
select members of a class defined after the template. Only unqualified
calls add candidates through ADL, including in imported templates.

[Argument-dependent lookup](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.argdep)
keeps two visited sets. It associates the direct and indirect base
classes of a completed argument class. A base specialization contributes
its own template arguments only when it also occurs as an argument type.
This distinction avoids both [unrelated candidates](../tests/conformance/cases/templates/adl-base-argument.cpp)
and [unbounded instantiation](../tests/conformance/cases/templates/adl-base-pending.cpp)
through a chain of deferred template arguments.

For [dependent calls](https://timsong-cpp.github.io/cppwp/n5050/temp.dep),
the [expression parser](../src/front/expr.cpp) records whether the type of a
written cast depends on a template parameter. Even an identity conversion
can matter here. A [fixed target](../tests/conformance/cases/templates/lookup-cast-adl.cpp)
keeps the definition-time candidate set. A [value-dependent expression](../tests/conformance/cases/templates/lookup-constant-adl.cpp)
can also have a fixed type. The [pack expander](../src/front/pack.cpp)
marks the enclosing list before substitution, preserving dependency when
an expansion contributes [no arguments](../tests/conformance/cases/templates/lookup-expansion-adl.cpp).
Lookup remains conservative for compound dependent type-ids, aliases
and return types of nested calls.

For explicit function instantiation, first look up the terminal name.
A function and a variable template from
[different paths](../tests/conformance/cases/diagnostics/instantiate-inline-mixed.cpp)
can conflict even if just one template could match the declaration.

For an [unqualified instantiation](../tests/conformance/cases/templates/instantiate-edition-directive.cpp),
the N4861 profile follows [active directives](https://timsong-cpp.github.io/cppwp/n4861/basic.lookup.unqual)
during deduction, then checks
[where the instantiation appears](https://timsong-cpp.github.io/cppwp/n4861/temp.explicit).
In [N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.meaning#3.3) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/dcl.meaning#3.3), only
templates nominable in the target namespace take part in deduction.
The [query](../src/front/lookup.cpp) walks the namespace and its inline
namespace set, comparing the declaration owner after stripping internal
module prefixes. It excludes
[unrelated templates introduced by using-declarations](../tests/conformance/cases/templates/nominable-using.cpp)
and [using-directives](../tests/conformance/cases/templates/nominable-directive.cpp).
The ordinary overload set retains such introductions.

[SemanticContext](../src/front/lookup.hpp) contains the definition and
instantiation epochs, current file and module visibility. A declaration
index retains the first binding of a namespace type or object and records
the separate sites of using-declarations and using-directives. Members
and locals retain their class or block order. The enclosing function stays
active inside local classes. The innermost declaration scope determines
where an alias or inherited member is introduced.

The overload log can contain a `lookup.excluded` event for a later
declaration or introduction, even if ADL subsequently finds the same
entity. This evidence is local to one compilation. Definition-time checks in
`Parser::check_definition_names` now scan multi-statement template
bodies with block-scoped local declaration tracking, diagnose missing
qualified namespace names (where ADL never applies), and diagnose
missing unqualified calls whose arguments are strictly non-dependent.
Remaining work includes moving direct parser table reads behind these
queries and recording complete lookup paths for qualified names.

## Retry a parenthesized expression

A type name after `(` can start either a type-id or an expression. In
`(int(x) + 1)`, probing the first interpretation can open a parameter
scope before the parser discovers that `x` names an object. The
[type-id probe](../src/front/expr.cpp) restores the outer scope depth,
class context, annotations, access checks and unevaluated-operand state
before retrying. The [tuple example](../tests/conformance/cases/language/probe-local-tuple.cpp)
checks that even a hidden binding from a previous member stays out of a
lambda's capture list.

A specialization completed during lookahead can be reused by the
expression. Its first observations remain in the semantic log as
tentative. This recovery is local to the parser. Staged definitions in constant
evaluation use the separate reflection context, which isolates pending
`define_aggregate` records from layout, member, designator,
completeness-trait and nested aggregate queries until the enclosing
`consteval` block commits, and carries the active module name into
reflection substitutions.

## Preserve identity at the object boundary

An unnamed namespace can contain a class with the same spelling in
two translation units. Its layout can differ. The type carries a
translation-unit-local flag through cv and compound types, class
specializations, packs and template template arguments. Folded constant
arguments also retain local addresses from symbolic relocations,
including [structural values](../tests/conformance/cases/templates/identity-local-structural.cpp).
The flag governs the emission of functions, their static locals, and
template data. CFIR local symbols are renamed on linking. The native
backend keeps them local in the object file.

[This two-file example](../tests/conformance/cases/templates/identity-local-static.cpp)
checks both outcomes. The two unnamed enumeration types have separate
counters. Both uses of the same externally shared specialization observe
one counter. Module interfaces also reject non-local declarations
outside `module :private;` that expose translation-unit-local types
(`E.module.exposure`) in function signatures, variables, exported
aliases, base classes, data members, template parameter defaults,
or `constexpr`/`inline` variable initializers, `inline`,
`constexpr`, `consteval`, or in-class-defined member function bodies,
and non-local module-interface templates (both at definition time and
on instantiation, scoped to the template's own module), while keeping
unnamed namespaces, `static` helpers, non-exported aliases, non-inline
definitions, local classes inside inline functions, importer-supplied
TU-local template arguments, and usable integral constant values exempt.

### Compare definitions across source units

One [definition index](../src/front/odr.cpp) lives as long as the
translation graph. It retains token sequences and selected bindings
by value so a unit can release its AST after translation. It compares
token boundaries and named module attachment for ordinary external
classes, named enumerations, inline functions and variables, and
selected template definitions. For a declaration of several variables
the index combines the shared specifiers with
[one declarator](../tests/conformance/cases/language/odr-inline-separated.cpp)
at a time. It also checks declared types, enumerator values and selected
bindings in initializers and function bodies.

Internal objects normally have different identities. A matching integral constant read
[by value](../tests/conformance/cases/language/odr-equal-constant.cpp)
can qualify for the [ODR exception](https://timsong-cpp.github.io/cppwp/n4950/basic.def.odr).
[Taking its address](../tests/conformance/cases/diagnostics/odr-constant-address.cpp)
changes the answer.

The [template identity](../src/front/redeclaration.cpp) uses positional
parameter names to distinguish overloads and partial specializations.
Comparing a definition requires no instantiation. At the end of a unit,
the index also checks corresponding uses in already instantiated free
function bodies. This can catch a
[different ADL target](../tests/conformance/cases/diagnostics/odr-template-adl.cpp)
while leaving an [unused member](../tests/conformance/cases/language/odr-template-unused.cpp)
uninstantiated.

For an implicit default constructor the index walks retained global
initializers and function bodies. It compares the selected constructor
for each [base](../tests/conformance/cases/diagnostics/odr-ctor-base.cpp) or
[member](../tests/conformance/cases/diagnostics/odr-ctor-template-default.cpp)
by construction slot, including array elements, virtual bases and
nested initialization. This also covers class template specializations.
A discarded probe can create an initializer in the node arena without
leaving it in a definition. Starting at retained roots avoids treating
that as a use. A [complete type](../tests/conformance/cases/language/odr-ctor-unused.cpp)
can still have an uninstantiated member initializer.

For implicit copy and move constructors the index retains the
[operation selected at initialization](../src/front/call.cpp) on the
corresponding expression. A plain name can denote the source of a
memberwise copy without an explicit call in the tree. The index visits
the selected subobject constructors in the same order as lowering
and compares the slots for [copy](../tests/conformance/cases/diagnostics/odr-copy-member.cpp)
and [move](../tests/conformance/cases/diagnostics/odr-move-array.cpp)
separately. [One operation of each kind](../tests/conformance/cases/language/odr-copy-move-independent.cpp)
can legitimately select different overloads. A union copies its object
representation, so the walk stops at that union.

The same check covers [memberwise assignment](../tests/conformance/cases/diagnostics/odr-assign-member.cpp).
The index visits retained assignment expressions and [named calls](../tests/conformance/cases/diagnostics/odr-assign-named.cpp)
to explicitly defaulted operators. A slot identifies the containing
class, the special member, its declaration for an explicit overload,
and the [subobject position](../tests/conformance/cases/diagnostics/odr-assign-move-array.cpp).
[Const and mutable source overloads](../tests/conformance/cases/language/odr-assign-const-overload.cpp)
therefore have distinct slots. A conflict records both operators'
declarations and the use in each translation unit. See
[basic.def.odr](https://timsong-cpp.github.io/cppwp/n4950/basic.def.odr).

When a call supplies too few arguments to fill every parameter, the
[caller](../src/front/call.cpp) records the default expressions it
actually uses. The ODR check includes their original preprocessed
tokens. [Equal values](../tests/conformance/cases/diagnostics/odr-default-equivalent.cpp)
can have different spellings. Supplying
[an explicit argument](../tests/conformance/cases/language/odr-default-supplied.cpp)
leaves that parameter's default out of the comparison. This evidence
is collected only for jobs with multiple source inputs.

For a named call, [function template argument binding](../src/front/template.cpp)
retains the defaults used by each candidate until overload resolution
chooses one. Only the selected candidate contributes evidence to the
definition. The check compares the declaration pattern and parameter
position before comparing the spelling, the bound argument and any
retained calls in a constant argument. This catches both [different
types behind one alias](../tests/conformance/cases/diagnostics/odr-template-default-alias.cpp)
and [different calls with equal results](../tests/conformance/cases/diagnostics/odr-template-default-target.cpp).
An [earlier explicit call](../tests/conformance/cases/diagnostics/odr-template-default-cached.cpp)
can populate the specialization cache without consuming a default.
The [binding trace](protocol.md#semantic-observations) reports the
origin separately for each attempt.

A class, alias, variable or concept template-id can leave no call node.
During a multi-unit translation, the [parser](../src/front/decl.cpp)
identifies each opening `<` in the preprocessed source, including
[macro expansions](../tests/conformance/cases/diagnostics/odr-id-macro.cpp).
A successful application attaches the defaults to that occurrence.
A [previous explicit use](../tests/conformance/cases/diagnostics/odr-id-cached.cpp)
can share the specialization without sharing the default arguments.
The [definition index](../src/front/odr.cpp) compares corresponding
positions in declarations, inline bodies and observed function
specializations. It retains the spelling before parameter renaming and
the binding before [alias erasure](../tests/conformance/cases/diagnostics/odr-id-alias.cpp)
or constant folding. This detects differences even when a class need
never be completed. Compare [basic.def.odr](https://timsong-cpp.github.io/cppwp/n4950/basic.def.odr).

A used default can contain [another template-id](../tests/conformance/cases/diagnostics/odr-nested-chain.cpp).
Both the token parser and [typed substitution](../src/front/dependent.cpp)
record the omitted arguments. The index follows those uses from the
definition and from each [ordinary default argument](../tests/conformance/cases/diagnostics/odr-nested-call.cpp)
consumed by a call. It compares the token position relative to the
containing spelling and the parameter position within the template.
The two units can assign different occurrence numbers. Each pair of
corresponding occurrences is checked once, including when several
defaults [share a dependency](../tests/conformance/cases/language/odr-nested-repeated.cpp).
[Supplying the outer argument](../tests/conformance/cases/language/odr-nested-unused.cpp)
leaves the inner spelling outside this comparison.

A conflict records the current location and a note for the prior one.
Constructor selections and default arguments also point to the two
declarations supplying the disputed behavior.
The [job protocol](protocol.md#interpreting-a-result) marks these
cross-unit diagnoses as ill-formed with no diagnostic required.
The same comparisons apply to a source graph and to
[definition indexes saved during independent compilation](modules.md#compare-independently-compiled-definitions).
The check skips a source occurrence when repeated
substitution gives it several incompatible bindings. Dependent members
and assignment templates still need more binding evidence. Missing or incomparable
observations leave the rule unchecked.

### Distinguish scalar initialization contexts

`rank` checks implicit viability. The [converter](../src/front/conversion.cpp)
also knows whether the source is used for direct-initialization, list
initialization or a boolean condition. Keep this information on the
outer request. An inner aggregate element, list backing array or
function parameter still uses its own form of initialization.

* Direct-initializing `bool` from `nullptr_t` evaluates the operand and
  yields false. The special rule appears in
  [N4861](https://github.com/cplusplus/draft/blob/n4861/source/declarations.tex#L4251),
  [N4950](https://github.com/cplusplus/draft/blob/n4950/source/declarations.tex#L4418)
  and [N5050](https://github.com/cplusplus/draft/blob/n5050/source/declarations.tex#L5072).
  A contextual conversion can use it. A [bool parameter](../tests/conformance/cases/language/init-null-bool-overload.cpp)
  cannot. Construction, conversion and assignment traits use the
  corresponding context.
* Direct-initialization can select an explicit conversion function.
  A braced scalar also checks the conversion from the function's
  result for [narrowing](../tests/conformance/cases/diagnostics/init-scalar-narrow-pointer.cpp).
* A null member pointer has a known representation. Evaluation of
  the [source expression](../tests/conformance/cases/language/init-null-member-effects.cpp)
  can still have side effects, even in a constant expression.
* The fast path for a base subobject adjustment checks both `const`
  and `volatile` before applying an implicit pointer conversion.

### Deduce a conversion function result

[Argument matching](../src/front/match.cpp) distinguishes a call
argument, a conversion destination, a reference destination and nested
type matching. Only call arguments use the derived-class alternative
or initializer-list deduction. For [a conversion function](https://timsong-cpp.github.io/cppwp/n5050/temp.deduct.conv)
returning a reference, a value destination can cause array or function
decay. A reference destination retains the referred-to type. Array
decay [removes only the outer bound](../tests/conformance/cases/templates/conversion-template-array-decay.cpp).

[Alias expansion](../src/front/alias_pattern.cpp) places an outer
declarator before the function parameter list. Concrete deduction and
partial ordering use the [same decomposition](../src/front/function_pattern.hpp)
to distinguish a reference to a pointer from the ref-qualifier of a
member function. Deduce [a dependent exception specification](../tests/conformance/cases/templates/conversion-template-dependent-noexcept.cpp)
before considering a conversion to a potentially throwing pointer.
The [final check](../src/front/sema.cpp) applies the
[exact match requirement](https://eel.is/c++draft/over.ics.user)
after substitution, including for fixed conversion types with default
template arguments.

### Compare lists with several worst conversions

The [list conversion rules](https://timsong-cpp.github.io/cppwp/n5050/over.ics.list)
refer to the worst element conversion. [Ranking](../src/front/sema.cpp)
also accounts for an omitted array element initialized from `{}`.
For equal ranks, [overload resolution](../src/front/call.cpp) compares
corresponding explicit elements that reach the worst rank on either side.
It requires at least one position that reaches that rank on both sides.
If two positions favor opposite candidates, the elements leave a tie.
This applies recursively to [nested lists](../tests/conformance/cases/initialization/overload-list-opposed.cpp)
and to [deduction guides](../tests/conformance/cases/templates/guide-list-mixed-bases.cpp).

[CWG 2492](https://cplusplus.github.io/CWG/issues/2492.html) remains open.
This tie policy is an implementation choice. On the
[opposing conversions example](../tests/conformance/cases/diagnostics/overload-list-opposed.cpp),
GCC 14 reports ambiguity and Clang 19 accepts the call. When different
conversion functions [agree on a preference](../tests/conformance/cases/initialization/overload-list-mixed-functions.cpp),
cfcpp preserves it. A single viable function remains callable.

### Check named pointer and reference casts

The [cast checker](../src/front/cast.cpp) keeps a
[`static_cast`](https://eel.is/c++draft/expr.static.cast) request
distinct from the combinations permitted by a C-style cast. After
ordinary reference binding and conversion functions, it checks whether
a category change or an inverse base adjustment is available. The
subobject path retains the existing virtual-base check.

During constant evaluation a conversion to a base narrows the pointer
to that subobject. The [lifetime evaluator](../src/ir/vm_lifetime.cpp)
checks the actual type and offset before a downcast can recover the
original array bounds. The [layout walk](../src/front/constant.cpp)
keeps the inner row of a multidimensional array distinct from its
enclosing matrix, including inside an active union member.

[Virtual dispatch](../src/front/dispatch.cpp) uses the table's displacement
and type information to recover the dynamic object. The final overrider
can belong to another base. Its `this` pointer, a cross-cast and a covariant
return each need the range of the resulting subobject. The payload of a
[caught exception](../tests/conformance/cases/language/constexpr-virtual-exception.cpp)
has its own range within the propagation frame.

The scalar converter checks pointer conversions after decay and base
adjustment. It can convert a qualified `void*` back to a suitably
qualified object pointer. The [qualification cases](../tests/conformance/cases/language/static-conversion-nested.cpp)
exercise an intervening const pointer. The
[negative control](../tests/conformance/cases/diagnostics/static-conversion-nested.cpp)
would allow a write through an alias.

### Determine copy and move operations

[Class completion](../src/front/assignment.cpp) derives the parameter
of the implicit copy constructor and assignment operator for each
record. A class subobject that only accepts a mutable reference can
affect the signature of its containing type. Arrays use their element
type. In a copy from a const reference, [mutable members](../tests/conformance/cases/language/copy-cv-subobjects.cpp)
retain their own qualification. This affects overload selection and
[exception specifications](../tests/conformance/cases/language/assign-cv-exception.cpp).

The [transfer plan](../src/front/transfer.cpp) distinguishes the
properties of a defaulted declaration from the operation chosen at a
use. A defaulted move defined as deleted
[remains visible in reflection](../tests/conformance/cases/library/defaulted-move-deleted-reflection.cpp).
Overload resolution can then [use the copy](../tests/conformance/cases/language/defaulted-move-fallback.cpp).
An [explicitly deleted move](../tests/conformance/cases/diagnostics/defaulted-move-explicit-delete.cpp)
can still win and cause an error. See
[class.copy.ctor](https://timsong-cpp.github.io/cppwp/n4950/class.copy.ctor)
and [class.copy.assign](https://timsong-cpp.github.io/cppwp/n4950/class.copy.assign).

A copy or move constructor may have [trailing default arguments](https://timsong-cpp.github.io/cppwp/n4950/class.copy.ctor).
A memberwise copy prepares an ordinary call with a placeholder for
the source reference. Lowering supplies the address of each matching
subobject and evaluates the remaining arguments separately. In an
[array copy](../tests/conformance/cases/language/copy-default-lifetime.cpp),
temporary cleanup runs before the next element. If initialization
fails, [completed elements](../tests/conformance/cases/language/copy-default-cleanup.cpp)
are destroyed in reverse order. The enclosing implicit constructor's
[exception specification](https://timsong-cpp.github.io/cppwp/n4950/except.spec)
accounts for those argument expressions. A [trait query](../tests/conformance/cases/library/copy-default-nothrow-dependent.cpp)
can require a deferred default while leaving the constructor body
uninstantiated. Omitted arguments cannot break a [tie between identical
source bindings](../tests/conformance/cases/diagnostics/copy-default-ambiguous.cpp).
Copy-initialization [filters explicit constructors](../tests/conformance/cases/language/copy-default-tie-explicit.cpp)
before comparing them.

[Memberwise assignment](https://timsong-cpp.github.io/cppwp/n4950/class.copy.assign)
uses an lvalue destination even in a [move assignment](../tests/conformance/cases/language/assign-receiver-move.cpp).
It compares reference bindings by the same [ordering rules](../src/front/partial.cpp)
as an ordinary call. A [better destination and better source](../tests/conformance/cases/diagnostics/assign-receiver-cross.cpp)
in different candidates leave no winner. A defaulted definition retains
its own declaration when the object at the [original call](../tests/conformance/cases/language/assign-receiver-default-body.cpp)
was an xvalue. A selected operator returning a class object has a
[discarded result](../tests/conformance/cases/language/assign-receiver-discard.cpp)
with a destructor.

For [assignment by value](../tests/conformance/cases/language/assign-value-member.cpp),
the member call has two placeholders. The left one denotes the
destination and the right one supplies the argument for a separate
parameter object. A [mutable subobject](../tests/conformance/cases/language/assign-value-const.cpp)
can select a different constructor from a const subobject of the same
type. Selecting an accessible assignment operator can make the
[enclosing assignment viable](../tests/conformance/cases/library/assign-value-copy-traits.cpp).
Defining its body can then [fail to copy the parameter](../tests/conformance/cases/diagnostics/assign-value-deleted.cpp).
The generated call checks access in the enclosing class and preserves
[cleanup on exceptions](../tests/conformance/cases/language/assign-value-throw-after.cpp).

The [handler declaration](../src/front/except.cpp) also prepares
copy-initialization. The [runtime match](../src/front/unwind.cpp) supplies
the address of the exception object or a base subobject. The handler
becomes active [after parameter initialization](https://timsong-cpp.github.io/cppwp/n4950/except.handle).
An exception escaping the copy constructor or an argument-producing
function during this step [terminates execution](https://timsong-cpp.github.io/cppwp/n4950/except.terminate).

[Pointer handlers](../src/front/exception_pointer.cpp) first test
the exception type itself. An exact pointer reference designates the
object, so assignments persist across rethrow. For a permitted
conversion, the throwing and catching units each describe the static
type. Their profiles encode the pointer and member layers, array
bounds, cv-qualifiers and direct function exception specification.
Comparing one row per layer avoids enumerating qualification variants.
A pointer-to-class conversion searches the public unambiguous bases
of the static pointee. A null value still requires a match but never
loads a virtual base pointer. Conversion to a const reference uses a
separate temporary. The VM also preserves the pointee's type on a
conversion to `void*` and the single-object extent on an upcast.

## Complete an aggregate template

A [dependent class](../src/front/dependent_class.cpp) records base classes,
fields, nested types and member declarations. Each field has its own
site and can refer to an earlier template, a fixed class or a template
parameter. The first use of a specialization may need only its name.
When a [complete type is required](https://timsong-cpp.github.io/cppwp/n4950/temp.inst),
select the definition before substituting any field. Thus a
[partial specialization](../tests/conformance/cases/templates/field-pattern-selection.cpp)
can avoid an invalid array in the primary. The binding survives
[parameter renaming](../tests/conformance/cases/templates/field-pattern-array.cpp)
across a forward declaration.

[Member substitution](../src/front/dependent_members.cpp) completes
by-value subobjects and applies the ordinary layout and special member
rules. A [nested class](../tests/conformance/cases/language/member-class-throw-indirect.cpp)
can remain incomplete. Selecting an overload can require its constraint
without requiring its body or the defaults of unused parameters.
[Default arguments and member initializers](../src/front/member_init.cpp)
share `Context::default_initializers`. Each entry retains the definition
scope, the owner and either tokens or a bound expression. An explicit
initializer can bypass the default entirely.

The [module reader](../src/front/declaration_image.cpp) decodes a template
head in declaration order. An inner head starts with the visible outer
parameters, so a default and a function body use the same parameter indices.
The [module binder](../src/front/module_templates.cpp) restores each type and
default in the provider's scope. The reader checks that a function parameter
pack expands a type parameter pack before making it available to a fold.

The [body instantiator](../src/front/dependent_body.cpp) binds function
parameters and packs when a definition is needed. Free functions and
members share the statement walk and the ordinary return rules.
Constructors initialize bases and fields in declaration order.
[List substitution](../src/front/dependent_value.cpp) preserves nesting,
designator locations and the distinction between `.x{v}` and `.x = {v}`.
The [initialization rules](../src/front/init.cpp) then select constructors,
distribute elided braces and check narrowing against the destination.
The [completion trace](protocol.md) distinguishes substitution from
replay for syntax outside the supported grammar.

## Substitute a dependent type

During [constraint ordering](../src/front/order.cpp) each template
parameter first maps to its own position. Concept substitution composes
these mappings through [aliases and defaults](../tests/conformance/cases/templates/constraint-mapping-alias.cpp).
The [type normalizer](../src/front/redeclaration.cpp) qualifies the
substituted type as a whole, so `const P` for `P = T*` denotes a
constant pointer. It also collapses references. The original atomic
expression still determines identity. Two different parameters remain
distinct even when both happen to bind to `int` for the current call.
For [standalone imports](../tests/conformance/cases/modules/semantic-alias-mapping.cpp),
omitted arguments can be projected from bound defaults in the
declaring head without loading the original source. More complex
dependent declarators and arbitrary expression equivalence remain open.

For [template arguments](../tests/conformance/cases/templates/constraint-template-entity.cpp),
compare the declarations named by each mapping as specified in
[temp.constr.atomic](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.atomic)
and [temp.type](https://timsong-cpp.github.io/cppwp/n5050/temp.type).
A qualified name and a namespace alias can denote the same template.
Identical local names in two namespaces can denote different templates.
Fill missing [arguments of a class template-id](../tests/conformance/cases/templates/constraint-class-defaults.cpp)
in order. At a use of a [template template parameter](../tests/conformance/cases/templates/constraint-head-defaults.cpp),
apply the defaults in its own parameter list first, as specified by
[temp.param](https://timsong-cpp.github.io/cppwp/n5050/temp.param).
In the C++20 control for this case GCC 14 and Clang 19 picked the
overload using that default. MSVC 19.52 diagnosed ambiguity in the
positive case and accepted the [reduced negative case](../tests/conformance/cases/diagnostics/constraint-head-defaults.cpp)
that compares against the argument template's default.

For [constant arguments](../tests/conformance/cases/templates/constraint-value-default.cpp)
the ordering pass uses the [specialization binder](../src/front/template.cpp)
in the declaring scope. A later concept argument or default can use
the converted value of an earlier parameter. Identity retains the
deduced type of an `auto` argument, the referent of a pointer or reference
and the components of a structural value.

A mapping keeps fixed types alongside their spellings. For example, in
[an imported alias](../tests/conformance/cases/modules/semantic-mapped-alias-mixed.cpp)
the target `X<T, sizeof(U)>` can have a symbolic first argument and a
fixed second argument. The expression uses the alias's bindings and the
conversion uses the destination parameter's head. This distinction also
applies to [pointer arguments](../tests/conformance/cases/templates/constraint-fixed-address.cpp)
and [individual pack elements](../tests/conformance/cases/templates/constraint-fixed-pack.cpp).
The pass leaves a [dependent size](../tests/conformance/cases/diagnostics/constraint-fixed-dependent.cpp)
symbolic even if the current call supplies the same type.
It compares each target of an atomic mapping separately so that
[two different argument lists](../tests/conformance/cases/diagnostics/constraint-value-boundaries.cpp)
cannot coincide just because their substitutions print the same tokens.
For [nested arithmetic](../tests/conformance/cases/diagnostics/constraint-composition-precedence.cpp),
the dependent expression tree supplies parentheses before the next
substitution. For example, mapping `X` to `N + 1` inside `X * 2` produces
`(N + 1) * 2`. Ordering does not attempt algebraic simplification.

The [alias matcher](../src/front/alias_pattern.cpp) supplies a useful
migration boundary. Deduction against the expansion of `void_t<T&>`
alone loses the requirement to form `T&`. The [matcher](../src/front/match.cpp)
now retains the written alias and checks it after binding the parameters.
A failure in the immediate context discards a candidate. An error in a
required definition can still terminate translation.

[DependentType and DependentApplication](../src/front/dependent.hpp) represent
a fixed type, a positional parameter or an application of an alias
or class template with cv, pointer, reference and array layers. Each operator
retains its source site. An application retains the declaration
selected at definition time.
Substitution checks explicit arguments in the caller's scope, including
[discarded arguments](../tests/conformance/cases/templates/alias-nested-discard.cpp),
then evaluates the alias with its own bindings. Redeclaration matching
can follow just the selected argument while preserving
[the layer a qualifier applies to](../tests/conformance/cases/diagnostics/alias-nested-bad-redecl.cpp).

Each [array bound](../tests/conformance/cases/templates/alias-array-grid.cpp)
is a separate expression with its own parameter positions. Substitution
forms the elements first, then applies each enclosing dimension. An
omitted outer bound remains unknown. The [same check](../src/front/dependent.cpp)
for invalid bounds and element types serves immediate substitution
contexts and [reflection](../tests/conformance/cases/library/reflect-array-substitute.cpp).
Errors inside a required class definition can still escape the probe.

For a bound alias the same projection supplies the shape for
[deduction](../tests/conformance/cases/templates/alias-shape-partial.cpp).
For example, applying `const` to a substituted pointer produces
`T* const`. It leaves the pointed-to type unchanged. This step can
also [collapse references](../tests/conformance/cases/templates/alias-shape-default.cpp)
introduced by defaults. Matching retains the original application for
the subsequent substitution checks. A [fixed class](../tests/conformance/cases/templates/alias-fixed-name.cpp)
can be bound at the alias declaration even before its definition.

The [binder](../src/front/template.cpp) borrows explicit syntax or a
sequence of resolved type and value arguments. A [reflection query](../src/front/reflection_substitute.cpp)
can supply the template declaration itself, a type, a constant expression
or an lvalue. It shares conversion, parameter kind checks, pack expansion,
constraint evaluation and pending class bindings with written applications.
Variable specializations return the binding for the primary, including on
a cache hit. This keeps the order of the supplied and defaulted arguments
even if a partial specialization rearranges them. A [later partial specialization](../tests/conformance/cases/library/reflect-substitute-pending.cpp)
can still apply when the class is completed. An exported alias with a
retained target contributes its type structure to the [module index](modules.md).

[Omitted arguments](https://timsong-cpp.github.io/cppwp/n4950/temp.arg)
use the declaration's environment. For `template<class T, class U = T*,
class V = Box<U>>`, substitution into `V` uses the previously bound
`U` of this template. [Merging defaults](https://timsong-cpp.github.io/cppwp/n4950/temp.param)
retains the original operator locations and parameter positions even if
[a later definition changes the names](../tests/conformance/cases/templates/default-type-merged.cpp).
Deduction, specialization checks, reflection and ordinary binding can
share these type-ids. An override skips the default completely.

[Integral expressions](../src/front/dependent_value.cpp) use the same
parameter positions. A retained tree can mix ordinary type arguments
with `bool` and integer literals (decimal, octal, hex, binary with
standard suffixes), fundamental integral parameters (and non-dependent
integral aliases), arithmetic, shift, bitwise, comparison and logical
operators. Substitution invokes the frontend's ordinary operators,
conversion/narrowing checks and constant evaluator. Each completed
default feeds its folded result to the next one, including
[repeated references](../tests/conformance/cases/templates/dependent-value-recursive-default.cpp).
An [invalid constant or narrowing conversion in a discarded argument](../tests/conformance/cases/templates/dependent-value-narrow.cpp)
still excludes that candidate. Alias comparison follows the
[specialization identity rules](https://timsong-cpp.github.io/cppwp/n4950/temp.type)
when parameter remapping makes an integral expression nondependent.

The expression reader accepts at most 64 primary or unary steps and
limits nesting to 64. Longer expressions, overloaded operators and
other parameter types use ordinary parsing. Constrained nested patterns,
member templates and pack expansions can also use token replay. Check the
`last_substitution` field on a candidate to
distinguish the two paths and inspect nested [expansion sites](protocol.md).

Class completion stops expanding the enclosing packs at a member
template declaration. The parser saves that declaration in its lexical
environment and resumes at the following member. For both source and
semantic class patterns, [parameter preparation](../src/front/function_pattern.cpp)
expands a [fixed class prefix](../tests/conformance/cases/modules/semantic-member-pair-prefix.cpp)
before call deduction. A pattern containing an unbound member pack,
such as `Pair<U, V>... p`, waits for the member arguments. Deduction
matches the class element at the same position and keeps a
[pack size query](../tests/conformance/cases/templates/member-pack-pair-count.cpp)
intact. Substitution checks the expansion lengths together.

Use the declaring class bindings for a [fixed explicit specifier](../tests/conformance/cases/diagnostics/member-pack-explicit.cpp)
and add the deduced bindings for a dependent one. Only a selected
definition expands its [body](../tests/conformance/cases/templates/member-pack-discarded.cpp)
and constructor initializers. A mismatch in a default or result type
can instead remove the candidate during substitution.

[TemplateNesting](../src/front/precedence.hpp) separates balanced
groups from template arguments when splitting parameter lists, locating
defaults and identifying expansions. A single `List<T...>` occupies one
parameter slot even for an empty pack. In
[`List<List<T...>, T>... p`](../tests/conformance/cases/modules/semantic-nested-args-doubled.cpp),
the inner argument carries its own expansion and the second `T` belongs
to the parameter pack. The image reader checks the two scopes separately.
A [parenthesized comparison](../tests/conformance/cases/modules/semantic-nested-args-grouped.cpp)
inside a template argument cannot close its enclosing list.

Each class template parameter scope records its owner. When lookup
reaches that scope in a class member, a declaration inherited from
a [non-dependent base](https://timsong-cpp.github.io/cppwp/n4950/temp.local)
can hide the parameter. Dependent bases and the leading return type
outside class scope need different treatment. Earlier block or function
bindings still win. This covers direct parameter bindings. Expressions
that recover dependency from saved tokens still require separate checks.

For [out-of-class definitions](../tests/conformance/cases/templates/lookup-inherited-later.cpp),
the parser normalizes a copy of the class template-id to match its head.
It then [binds the arguments by position](../src/front/redeclaration.cpp)
under the names used by the definition. The definition keeps its original
tokens. This matters for inherited names, unrelated names that coincide
with an earlier parameter, and [permutations of names](../tests/conformance/cases/templates/member-rebind-rotate.cpp).

[Member definitions](../src/front/member_definition.cpp) and
[explicit specializations](../src/front/specialization.cpp) share the
selected function's identity and default arguments. Declaration-only
requests made inside instantiations are tracked separately from direct
uses. This distinction permits resolving a still undefined member at
a later declaration. The [reverse dependency index](../src/front/redeclaration.cpp)
groups pending classes and delayed functions by the forward declaration
that supplied the primary pattern. A definition detaches its group,
rebinds parameters by position and resumes demanded bodies. A subsequent
explicit specialization can satisfy the demand first. The index skips
those entries. A failed tentative selection restores the pending binding
so a later use can still complete the class.

This index lives for one translation. It leaves [incomplete classes](../tests/conformance/cases/library/trait-incomplete-specialization.cpp)
lazy. Reuse across translations still needs dependencies on the full set
of lookup results, constraints, definitions and instantiation contexts.

When taking the [address of an overload set](../src/front/function_pattern.cpp),
the target signature participates in deduction. This includes the result
type. Call expressions and address resolution share the comparison of
function template patterns, with the return-type comparison enabled only
where it applies. Pattern parameters retain their defining template-head
so nested templates can independently rename an outer and an inner
parameter with the same index.

A [full class specialization](https://timsong-cpp.github.io/cppwp/n4950/temp.expl.spec)
binds the arguments of its primary once, including default arguments.
The canonical type links an earlier declaration, the definition and
later uses. Completing that type bypasses partial deduction. The
definition declares [ordinary members](../tests/conformance/cases/templates/specialized-class-default.cpp)
whose bodies and defaults require checks even if the class goes unused.
A member template may still have [its own template-head](../tests/conformance/cases/templates/specialized-class-template.cpp).
A forward declaration alone continues to suppress instantiation of the
primary. These rules cover namespace-scope full specializations.

[Function patterns](../src/front/function_pattern.cpp) decompose a
declarator for both deduction and [partial ordering](../src/front/partial.cpp).
The latter compares symbolic types in both directions. The declaring
class, result type, parameter list and exception specification share
the same bindings, so a repeated type can make a pattern more specific.
An [inner pack](../tests/conformance/cases/templates/partial-function-member-unary.cpp)
belongs to its function type. The containing call still consumes just
one function pointer. If neither direction succeeds, two viable
[patterns remain unordered](../tests/conformance/cases/diagnostics/partial-function-pointer-cross.cpp).

A trailing pack in a nested function type or template-id has its own
element positions. The surrounding parameter index cannot split a
[repeated pack](../tests/conformance/cases/templates/partial-nested-wrapped.cpp)
into unrelated sequences. Deduction tracks the length separately,
including an [empty sequence](../tests/conformance/cases/templates/partial-nested-empty.cpp).

For a [non-final function parameter pack](../tests/conformance/cases/templates/nondeduced-function-pack.cpp)
the matcher skips only the elements supplied explicitly or bound by
another parameter. It then matches the following fixed parameters and
the trailing expansion, if present. The [body binder](../src/front/dependent_body.cpp)
keeps one slot per written parameter. Each pack refers to its own
sequence of arguments, including an empty one. A fold, an index and
`sizeof...` use that slot after import. The image reader rejects a
fold that reads a different pack as its element.

By-value array parameters lose only the first bound. Deduction and
ordering both use the resulting [pointer to an array](../tests/conformance/cases/templates/adjust-array-matrix.cpp).
An array reference retains every bound. When an
[alias supplies the dimensions](../tests/conformance/cases/templates/alias-axis-default.cpp),
the matcher projects the selected arguments and defaults onto the
caller's declarator. A single bound parameter can be deduced. An
[expression containing that parameter](../tests/conformance/cases/templates/alias-axis-nondeduced.cpp)
must wait for substitution. The projection has a fixed expansion budget.
The original application still checks even
[discarded defaults](../tests/conformance/cases/templates/alias-axis-skip.cpp).

[Call deduction](../src/front/template.cpp) checks the argument count
before satisfying constraints for candidates with a known parameter
list. This avoids a [recursive constraint](../tests/conformance/cases/templates/arity-before-constraints-ctor.cpp)
when probing a move constructor. A default argument on a prior
declaration remains available. An expansion with uncertain length
defers the check to the substituted signature. Address selection and
reflection use separate lookup modes because a function can be named
without being called.

The frontend distinguishes a special member defaulted on its first
declaration from one [defaulted later](../tests/conformance/cases/language/defaulted-late-field.cpp).
For the latter it checks deletion at the definition, generates the
required initialization or transfer, and preserves the declared
exception specification. This distinction also controls triviality,
[value initialization](../tests/conformance/cases/vm/defaulted-late-uninitialized.cpp)
and the [reflection query](../tests/conformance/cases/library/defaulted-late-reflection.cpp)
for a user-provided function.

A [user-provided destructor](../src/front/special.cpp) can be declared
where a type stored through a pointer is incomplete. The definition
triggers access checks and instantiation of its base and member
destructors. This lets [an owner](../tests/conformance/cases/language/destructor-definition-complete.cpp)
complete its implementation type before the handle deletes the pointer.
Defining the owning destructor [too early](../tests/conformance/cases/diagnostics/destructor-definition-incomplete.cpp)
exposes the C++26 incomplete-delete diagnostic.

A member class has a type as soon as the enclosing specialization is
formed. [Its definition](../src/front/deduction.cpp) retains the base
clause, body, access, alignment and enclosing bindings. A completeness
request consumes that pending definition and any saved out-of-class
members. This lets a [nested cursor](../tests/conformance/cases/templates/member-class-crtp.cpp)
derive from a class that is incomplete when its enclosing base is formed.

The [class-head parser](../src/front/template.cpp) keeps a dependent
alignment with the pattern. [Pack expansion](../src/front/pack.cpp)
repeats the entire specifier, including its delimiters. The selected
specialization then checks each operand using its own bindings.
A [qualified name](../tests/conformance/cases/templates/alignas-name.cpp)
inside the operand keeps its meaning even if its last component has
the same spelling as the template. [Layout and storage](layout.md#declared-alignment)
use the combined result.

The [selection log](protocol.md#template-specialization-observations)
records competing patterns in each selection attempt. The
[semantic log](protocol.md#semantic-observations) follows a single entity
across naming, rebinding, completion and reuse. It also records nested
constraint checks and tentative substitutions. Both observe work as it
happens. Neither should force an instantiation to explain it.

## Imports, reflection and invalidation

A [module interface](modules.md) may contain an export index with the
declaring module, re-export paths, signatures and generated class layout.
Replay images rebuild declarations from the bundled token streams.
For [declaration-only interfaces](modules.md#declaration-only-interfaces)
the graph instead restores an owned [declaration table](../src/front/module_declarations.hpp)
in the receiving context. Both paths introduce the functions through
the same declaration and export services. The graph checks the new
index against those declarations. The first binding point records
whether an import introduced it. This separates a dependency's
declarations from locally declared aliases and namespace extensions.
[Alias reflection](../tests/conformance/cases/modules/reflect-alias-targets.cpp)
resolves the owning declaration before interning a handle. The canonical
type alone cannot identify the alias.

[Dependent lambdas](../src/front/dependent_lambda.cpp) save the capture
initializers, template parameters, signature and body in the declaration
table. Substitution uses the ordinary closure builder in the enclosing
instantiation. This recreates the capture bindings before resolving a
nested lambda and keeps different specializations independent.

The [object importer](../src/front/module_objects.cpp) interns the
type and computes a symbol from the qualified name in the owning
module. The declaration index points to the same object through
multiple import paths. The export binding follows the definition
when it replaces an earlier extern declaration. Ordinary definitions
stay in the provider. The importer emits an inline constant with
the same weak symbol. It checks each constant's byte count and scalar
representation against the layout, including nested arrays and fields.
It uses the ordinary static storage builder, including its alignment,
weak definition and thread storage rules. This separates
the value used for constant evaluation from the storage selected by
an address expression.

[Address resolution](../src/front/module_addresses.cpp) runs after
every namespace object has an identity. Each binding records a pointer
slot, the name by which the provider knows the target, an offset and a
half-open range within the target. The importer finds the target through
its local bindings, checks the slot and range against the two types and
reconstructs the symbolic relocation. The end of the range can represent
a one-past pointer. A reference requires a position inside the range.
The export index separately checks the resolved symbol and bounds.
For a [base address](../tests/conformance/cases/modules/base-addresses.cpp)
the range describes the base within the named object. A conversion to
`void*` can also retain the designated type. The reader checks that
designation against the target layout before restoring the relocation.
Changing only a target name can therefore invalidate a consumer even
if both referents have the same type and value.

The [class importer](../src/front/module_records.cpp) splits identity
declaration from field definition so templates are restored between the
two phases. Fields, aliases, objects and function signatures can then
reference concrete specializations of primary aggregate class templates.
Only by-value containment requires a definition during field layout. For
an array field, follow all dimensions to the element before deciding if
its class must be complete. Template arguments referencing a record that
is currently being defined (such as `Ptr<Node>` inside `Node`) remain
incomplete until the enclosing record finishes. Array bounds are stored
from the innermost layer out. The importer checks each layer and rebuilds
the array through the ordinary type system.
The walk detects cycles, computes the target
layout with the same field placement routine as a source definition
and completes implicit special members. Named and unnamed bit-fields
keep their positions. A completed reflected aggregate goes through
the same process as a handwritten definition.

The [template importer](../src/front/module_templates.cpp) rebinds
public field types in declaration order before publishing a class
template. Each field retains its location and mutability. The
[image reader](../src/front/declaration_image.cpp) checks field names,
parameter positions and references to earlier templates. With no
token body, [aggregate deduction](../src/front/guide.cpp) derives the
fictional parameter types from these same patterns. Completing the
specialization [substitutes each field](../src/front/dependent_members.cpp)
and uses the ordinary checks and layout rules.

An [alias template](../src/front/module_templates.cpp) owns its
parameter positions, defaults, cv and declarator layers. The defining
module determines the entities referenced by a fixed type or an earlier
alias. Import rebinds the whole pattern before publishing the template,
so an application cannot refer to itself or a later alias. Ordinary
instantiation, deduction and reflection use these bound nodes.
The import path supplies a source location for the alias even when
there is no declaration body to replay.

An `int` parameter carries the receiving context's integer type. Its
[expression tree](../src/front/dependent_value.cpp) uses positional
references. The [reader](../src/front/declaration_image.cpp) validates
the operator, arity and kind of each referenced parameter. A default
can refer only to preceding parameters. An array bound in the target
can refer to any integer parameter. Imported defaults are evaluated
only when omitted. An [incremental build](../tests/incremental.py)
invalidates consumers when a hidden default changes an array dimension.

The [end of an import](../src/front/module_local.cpp) also separates
the lifetime of a declaration from the visibility of its name. An
implementation unit shares the module domain, even when its static
declarations have separate identities.

Indices do not replace the private definitions needed by an exported
template. A declaration's display name alone cannot establish ODR
equivalence across translation units.

[EvaluationContext](../src/front/reflection.hpp) distinguishes a probe,
a required constant expression and a consteval block. It records the
active module when installing the constant evaluator. A
[namespace member query](reflection.md#namespace-queries-across-modules)
can therefore use a different set of bindings each time it visits the
same namespace. Aggregate
definitions accumulate in the block's private list. The frontend checks
the enclosing scope and completion state, then publishes the list only
after evaluation succeeds. Failed probes cannot inject a declaration.
This transaction covers aggregate injection. Other speculative operations
still require their own handling of mutable frontend state.

[Module integration tests](../tests/modules.py) exercise a generated
record, an exported template and a private helper reached through a
re-export. They edit the provider, reject mixed snapshots and compare
repeated imports from saved images. Further cache reuse must account for
the dialect, proposal revisions, target, resources, visible declarations
and reachable definitions. Adding an overload can invalidate a previous
negative lookup.
