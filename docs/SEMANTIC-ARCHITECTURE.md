# Frontend semantic architecture

This is the design for the next frontend changes. The current compiler
still uses [Context](../src/front/ast.hpp), a stack of parser scopes,
canonical types and token replay. Migrate one query at a time so the
[requirement inventory](../tests/conformance/requirements.toml) and the
existing template, module and reflection suites can catch regressions.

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

Move the remaining direct table reads behind a lookup service. As
dependent expressions acquire a semantic representation, store the
lookup point alongside the enclosing scopes, import set, access context
and evaluation mode. A trace should distinguish candidates excluded
by declaration order from candidates rejected during overload resolution.

## Substitute a dependent type

The [alias matcher](../src/front/alias_pattern.cpp) supplies a useful
migration boundary. Deduction against the expansion of `void_t<T&>`
alone loses the requirement to form `T&`. The [matcher](../src/front/match.cpp)
now retains the written alias and checks it after binding the parameters.
A failure in the immediate context discards a candidate. An error in a
required definition can still terminate translation.

1. Represent an alias use, its arguments and source sites in the
   dependent AST. Preserve definition-time bindings for non-dependent
   names. Keep the instantiation point and deduced arguments separately.
2. Have substitution return a type or structured failure. Record the
   phase and original site. Keep deduction, deferred checks, constraint
   satisfaction and ordering as separate decisions. Preserve laziness
   for a [pending class](../tests/conformance/cases/library/trait-incomplete-specialization.cpp).
3. Compare replay and AST substitution on the same immutable inputs.
   Check reference collapsing, nested expansions, ambiguous partials,
   failed requirements and hard errors. Compare the winner and diagnostic
   location as well as acceptance. Retire token replay for that form only
   when those observations agree.

The optional [selection log](protocol.md#template-specialization-observations)
records actual attempts today. An attempt number links events within a
log. Instance text is a display value. Future events should also carry
entity and source IDs, rule references, parent causes and an indication
of tentative evaluation. Never force an instantiation to explain it.

## Imports, reflection and invalidation

Keep the [current interface reader](modules.md) as a comparison path
while introducing serialized declarations and dependencies. Check
identity across repeated imports, partitions and diamonds. Compare
ODR-relevant definitions across translation units. Include the dialect,
proposal revisions, target, resource snapshot, visible declarations and
reachable definition versions in cache dependencies. An edit that adds
an overload can invalidate a previous negative lookup.

Give [reflection](reflection.md) and ordinary syntax the same lookup and
access queries. A proposed evaluation context should distinguish a probe,
constant evaluation and committed declaration injection. Stage generated
declarations until their point of introduction. Roll back mutations on a
failed probe while retaining its trace. Test a reflected member used by
an exported template before and after an interface edit, then compare a
clean rebuild with the incremental result.
