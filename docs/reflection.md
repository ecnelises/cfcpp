# C++26 reflection

Select `-std=c++26`. The [reflection operator](https://timsong-cpp.github.io/cppwp/n5050/expr.reflect)
and [splices](https://timsong-cpp.github.io/cppwp/n5050/basic.splice) work
without a header. [`<meta>`](../lib/c++/include/meta) provides the name
`std::meta::info` for `decltype(^^::)`, queries, traits and facilities for
generating declarations. The implementation tracks the N5050 draft.

~~~cpp
#include <meta>

struct Pair { int first, second; };

constexpr auto members = std::define_static_array(
    std::meta::nonstatic_data_members_of(
        ^^Pair, std::meta::access_context::current()));

int sum(Pair p) {
  int result = 0;
  template for (constexpr auto member : members) {
    result += p.[:member:];
  }
  return result;
}

int main() { return sum({19, 23}); }
~~~

`members` retains the two field declarations in order. Each iteration of
the [expansion statement](status.md#expansion-statements) selects one
declaration at translation time. The generated function reads the two
integer fields of its argument at runtime.

## Identity and storage

The [frontend](../src/front/reflection.cpp) interns reflections within a
translation. A handle fits in one VM word. Its numeric value is private to
the evaluation machinery. Template specialization keys use the identity
of the represented entity. For example, `^^T` for a type alias is distinct
from `dealias(^^T)`. The latter represents the underlying type. A type-id
such as `^^T*` uses the denoted type in forming the pointer.

The checked VM resolves [queries](../src/front/reflection_query.cpp)
against the declarations of the current translation. For automatic
variables, each call frame can bind a declaration to a live object.
[Recursive invocations](../tests/conformance/cases/library/reflect-automatic-recursive.cpp)
can therefore read different values through the same reflection.
`constant_of` captures a value. `object_of` identifies an object with static
storage duration. `extract<T&>` binds a reference when permitted.

* [Function reflection](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.result)
  passes the selected function pointer through the constant evaluation
  service with its original type. The [overload test](../tests/conformance/cases/library/reflect-function-overloads.cpp)
  checks two signatures, one with `noexcept`. Use
  [pointer extraction](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.extract)
  to call the function. Asking for a function reference reports
  [a reflection exception](../tests/conformance/cases/library/reflect-function-extract-ref.cpp).
* A reflected scalar has a type and a target value. Class values use the
  same template parameter objects as ordinary constant template arguments.
  [Separate units](../tests/conformance/cases/library/reflect-object-units.cpp)
  can link to the same object.
* `std::define_static_string` and `std::define_static_array` promote
  data into read-only storage. A string literal contributes just one final
  terminator. Other ranges contribute every element, including any
  embedded nulls. Text returned by a [name query](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.names)
  has a terminator too, but a pointer into that text cannot be a constant
  template argument. Use `std::define_static_string` to promote a name.
* During promotion the VM exports target bytes, active union members and
  symbolic relocations. It rejects references to transient storage.
  Reflection handles and other consteval-only objects stay in the
  evaluator. A promoted array of integers or characters can be used by
  native code.

## Consteval-only signatures

A [function type](https://timsong-cpp.github.io/cppwp/n5050/basic.types.general#12)
can be consteval-only through a parameter or the return type. For
example, the following specialization becomes an immediate function
even though the body ignores the reflection.

~~~cpp
template<class T> constexpr int read(T, int n) { return n; }
int value = read(^^int, 42);
~~~

An [ordinary runtime argument](../tests/conformance/cases/diagnostics/reflection-signature-function-runtime.cpp)
would make that invocation ill-formed. The front end checks the
[escalation rules](https://timsong-cpp.github.io/cppwp/n5050/expr.const.imm)
when forming a declaration, after return type deduction and when
[instantiating an imported template](../tests/conformance/cases/modules/semantic-reflection-signature-member-template.cpp).
It checks earlier declarations again at the end of the translation
unit. A [later field](../tests/conformance/cases/diagnostics/reflection-signature-member-type.cpp)
can affect a signature through a cycle of pointers.

The restriction also applies to an [unused deleted declaration](../tests/conformance/cases/diagnostics/reflection-signature-copy.cpp).
A copy operation [defaulted on its first declaration](../tests/conformance/cases/templates/reflection-signature-copy-default.cpp)
can become immediate. These checks cover individual signatures and
selected library operations. For example, `unique_ptr` still declares
its deleted copy operations without `constexpr`, so instantiating
`unique_ptr<info>` currently produces `E.reflect.function`.

## Queries and generation

Use `access_context::current()` for access checks in the caller's lexical
scope, `unprivileged()` for the global namespace and `unchecked()` to
enumerate private members as well. `via` selects a designating class.
Class members are returned in declaration order, followed by synthesized
special members. Namespace queries use source locations for a reproducible
order. The [type trait queries](../src/front/reflection_traits.cpp) reuse
the library's specializations with the actual reflected types.

### Namespace queries across modules

The [namespace query](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.member.queries)
uses the module in the current evaluation context. Save a reflection of a
namespace in the [provider](../tests/conformance/cases/modules/units/ledger.cppm)
and query it [after import](../tests/conformance/cases/modules/reflect-namespace-saved.cpp).
It names the same namespace in both translations. The importer's query
sees four exported members. The provider's earlier query sees eight
members, including a file-local variable. An unchecked access context
does not add declarations from hidden dependencies.

The [implementation](../src/front/reflection_members.cpp) selects the
bindings visible from that module before comparing namespace names.
This lets the [two imports](../tests/conformance/cases/modules/reflect-namespace-diamond.cpp)
share a declaration while retaining members of both extensions. Selection
follows the [precedence rules](https://timsong-cpp.github.io/cppwp/n5050/basic.lookup.general)
for the tested namespace bindings. Evaluation across multiple template
definition and instantiation points still needs a richer context.

### Annotations and aggregate generation

An [annotation](https://timsong-cpp.github.io/cppwp/n5050/dcl.attr.annotation)
such as `[[=42]]` carries a structural constant. Equal constants in two
occurrences produce distinct annotations. `annotations_of` accepts an
optional type filter, and `extract<int>` can recover the value above.

A `consteval` block can build a list of `data_member_spec` results and
pass it to `define_aggregate`. The [example](../tests/conformance/cases/library/reflect-aggregate-clone.cpp)
copies the names and types of two fields into a forward-declared class.
The [definition](../src/front/reflection_aggregate.cpp) uses the target
layout rules, checks member names and bit-field widths, and completes
special members. Member descriptions accept power-of-two alignments up to
4096 bytes subject to natural alignment. This check alone does not establish
support for every over-aligned object in each native storage class.
`data_member_spec` checks [encoded identifiers](../tests/conformance/cases/library/reflect-member-name-validation.cpp)
as UTF-8 text, including NFC and the identifier character rules. Invalid
text raises `std::meta::exception`. The query checks the [original type of
each annotation](../tests/conformance/cases/library/reflect-member-annotation-type.cpp)
before calling `constant_of`. Its result participates in the identity of
the member description.
`no_unique_address` participates in member identity. The layout can
[overlap an empty member](../tests/conformance/cases/library/reflect-aggregate-overlap.cpp)
with an integer while keeping two empty members of the same type at
different addresses.

An [evaluation context](../src/front/reflection.hpp) separates a probe,
an ordinary constant expression and a declaration-producing consteval
block. `define_aggregate` stages the record and its members in the
block. Queries in the same evaluation — including `is_complete_type`,
`is_enumerable_type`, `size_of`, `alignment_of`, `bit_size_of`,
designator and member lists, completeness-requiring traits, and nested
`define_aggregate` calls — still observe the incomplete declaration
without forcing `complete_class`. A successful block publishes the
completed definition. A failed block or a discarded trial cannot
publish its pending definitions. Substitution also carries the
evaluating module name into its parser context. An ordinary
[constant expression](../tests/conformance/cases/diagnostics/reflect-injection-expression.cpp)
cannot perform that injection. See [constant reflection evaluation](https://timsong-cpp.github.io/cppwp/n5050/expr.const.reflect).

Nested [substitution probes](../tests/conformance/cases/library/reflect-staged-substitution.cpp)
consult the enclosing evaluation context. An alias that forms a pointer
can succeed while a constraint or an array bound that needs the staged
class size fails. The probe cannot instantiate the primary in place of
the pending specialization. On commit the generated class enters the
same specialization table as a written explicit specialization.
An [importer](../tests/conformance/cases/modules/reflect-injected-specialization.cpp)
can recover its primary, arguments and generated fields through a
re-export and still instantiate the primary for another argument.

When comparing definitions, the driver records the ordered member
descriptions only after the block succeeds. A replayed import restores
the definition without adding a second definition to the consumer's
[index](modules.md). A direct reflection-valued annotation uses the
identity of its target, independent of the order in which a translation
unit created its reflection handles. The same rule applies recursively
to [structural constants](../tests/conformance/cases/language/odr-injection-structural.cpp).
For a union, the compiler visits only the active member. An inactive
reflection can share its storage with an unrelated integer. The
[template argument key](../src/front/template_value.cpp) records
the reflected entities while preserving the original constant value
for extraction. This keeps corresponding [function signatures](../tests/conformance/cases/templates/reflection-object-link.cpp)
consistent across units under [temp.type](https://timsong-cpp.github.io/cppwp/n5050/temp.type).
Reflections of local declarations and class-valued annotations
containing references to such declarations still need wider coverage.

The [generated module](../tests/conformance/cases/modules/units/generated.cppm)
exposes an injected record and a function template that reads it. The
[module tests](../tests/modules.py) repeat this through a re-export,
rebuild after an implementation change and consume the interface without
the original producer sources.

A failed query can throw [`std::meta::exception`](../lib/c++/include/__cf/meta_exception)
during constant evaluation. `from()` identifies the query and `where()`
describes its call site. An escaping exception in a required constant
expression causes a diagnostic. Evaluation limits and hard errors in a
nested instantiation still stop translation.

## Reflect an alias specialization

[Substitution](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.substitute)
returns the reflection of the specialized alias. `template_of` and
`template_arguments_of` describe that alias, including [defaulted
arguments](../tests/conformance/cases/library/reflect-typed-alias-default.cpp).
Use `dealias` to inspect the target. Two different argument lists may
designate [the same target](../tests/conformance/cases/library/reflect-typed-alias-ignored.cpp).

[Reflection substitution](../src/front/reflection_substitute.cpp)
passes the type, value, object, function or template represented by each
argument to the [ordinary binder](../src/front/template.cpp) for primary
class, alias, variable and function templates, including member templates,
and for concepts. It checks
constraints, performs [pack conversions](../tests/conformance/cases/library/reflect-mixed-pack.cpp)
and applies omitted defaults in declaration order. A constrained alias
can use a [generated record across a re-export](../tests/conformance/cases/modules/reflect-mixed-import.cpp).
The alias keeps its own arguments even if the target discards them.

For [`template_arguments_of`](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.queries)
a reference argument reflects the [object](../tests/conformance/cases/library/reflect-mixed-reference.cpp)
or [function](../tests/conformance/cases/library/reflect-mixed-function.cpp)
it designates. This preserves a subobject's displacement without reading
a mutable object. A class argument designates its template parameter object.

## Reflect a function specialization

Saving a reflection fixes the [function template declaration](../tests/conformance/cases/library/reflect-bound-overload.cpp).
An overload added later cannot make a substitution ambiguous or satisfy
the request when the original constraints fail. The selected declaration
uses the same normalized signature that distinguishes ordinary overloads.
A later definition can [rename parameters](../tests/conformance/cases/library/reflect-bound-rebind.cpp)
while preserving its identity.

A written function template-id and a substitution both capture the
[successful binding](../tests/conformance/cases/library/reflect-bound-written.cpp),
including on a cache hit. Forming a signature normally leaves the body
uninstantiated. A placeholder result can require its definition, and
[a failing assertion in that definition](../tests/conformance/cases/diagnostics/reflect-bound-hard.cpp)
is a diagnostic even inside `can_substitute`.

The [module test](../tests/conformance/cases/modules/reflect-bound-import.cpp)
substitutes a generated type and a converted value into the function
selected by an exported reflection. The [image test](../tests/modules.py)
repeats this after removing both interface sources.
The [semantic log](protocol.md#semantic-observations) reports the binding
path, failed probes and when generated classes become visible.

## Verification and limits

~~~sh
build/bin/cfcpp-check --headers -std=c++26
python3 tests/conformance/run.py --bin build/bin --strict --filter '/(.*reflect-|.*reflection-signature-|reflection-transfer-|type-order-)'
python3 tests/run.py build/bin Source.test_reflection_traits
~~~

The [trait checks](../tests/programs/reflection_traits.cpp) compare library
and reflection queries. Header acceptance checks translation and IR
verification. Neither test establishes full clause coverage.

The current model uses the declarations visible to the parser when the
query runs. Evaluation contexts spanning module imports, default member
initializers, template instantiation and repeated evaluations can require
different visibility or injection timing. The staging mechanism covers
aggregate definitions. Other speculative parser state and nested
instantiations can still require rollback.

Linkage queries use the [declaration and its owner](https://timsong-cpp.github.io/cppwp/n5050/basic.link).
An exported class gives its [member functions and static data](../tests/conformance/cases/modules/units/semantic_link_query_member.cppm)
external linkage. A class with module linkage gives them module linkage.
Non-static data members have none. Reflected [template specializations](../tests/conformance/cases/modules/units/semantic_link_query_value.cppm)
use the owning template even when the implementation emits local storage.
More cases remain for friend redeclarations and mixed module attachments.

[Reflection-name lookup](https://timsong-cpp.github.io/cppwp/n5050/expr.reflect#5.1)
diagnoses a name found through a using-declarator. For example,
after `using Lib::T`, the simple reflection `^^T` is ill-formed.
The original [qualified name](../tests/conformance/cases/language/reflect-using-orig.cpp)
and a [pointer type](../tests/conformance/cases/language/reflect-using-pointer.cpp)
remain available. A more local declaration can hide the introduction.
A [namespace directive](../tests/conformance/cases/language/reflect-using-directive.cpp)
has different lookup rules. `members_of` leaves out types and templates
[only introduced from elsewhere](../tests/conformance/cases/language/reflect-using-nslist.cpp).

[`std::meta::extract`](https://timsong-cpp.github.io/cppwp/n5050/meta.reflection.extract)
checks qualifications on each pointer layer. A pointer to a data member
or an implicit object function must name the declaring class. To use it
as a derived member pointer, [convert the extracted value](../tests/conformance/cases/library/reflect-extract-member-base.cpp)
using ordinary member pointer conversion. An unrelated pointer type,
including a conversion from an object pointer to `void*`, fails extraction.
Reference extraction checks the variable or active local lifetime.
Extraction also supports dropping `noexcept` from a function pointer
and converting a captureless lambda to a function pointer.
`template [:r:]` pins function template splices to the reflected
overload. Reflected implicit special members (copy and move assignment)
are materialized on splice, address-of, and `std::meta::extract`.
Remaining gaps include non-template overload sets in splices.
