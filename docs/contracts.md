# C++26 contract assertions

Compile with `-std=c++26`. Function declarations can specify preconditions
and postconditions. A statement can check a property at a specific point
in a function. The language features work without including a header.

~~~cpp
constexpr int next(const int x)
    pre(x >= 0)
    pre(x < 100)
    post(result: result == x + 1) {
  contract_assert(x != 99);
  return x + 1;
}
static_assert(next(41) == 42);
~~~

## Evaluation policy

Use `-fcontracts=` to select an
[evaluation semantic](https://timsong-cpp.github.io/cppwp/n5050/basic.contract.eval).
Each enabled check runs once. The default is `enforce`.

| Option | Predicate | On violation at runtime |
| --- | --- | --- |
| `ignore` | Type-checked only | No runtime check |
| `observe` | Evaluated | Call the handler and continue if it returns |
| `enforce` | Evaluated | Call the handler and terminate if it returns |
| `quick-enforce` | Evaluated | Terminate immediately |

For constant evaluation the three checking modes use a terminating
semantic. A false predicate, escaping exception or inability to evaluate a
predicate in a required constant expression results in a diagnostic.
Runtime termination calls `abort` for a hosted native target, traps for a
freestanding target and reports `E.vm.contract` in the checked VM.

### Hardened library preconditions

In C++26 the library selects `quick-enforce` for the
[hardened preconditions](https://timsong-cpp.github.io/cppwp/n5050/structure.specifications)
covered by its 19 `__cpp_lib_hardened_*` feature macros. An invalid
access terminates without invoking a user violation handler, including
under `-fcontracts=ignore` and `-fcontracts=observe`. A required
constant expression that takes this path fails compilation.

The [shared check](../lib/c++/include/__cf/hardened) runs before
operations that rely on the precondition, such as calling a user
accessor for an out-of-bounds `mdspan` index. Earlier editions keep
their existing VM precondition diagnostics. The
[feature table](../tests/library_features.tsv) records the defining
header and minimum macro value for each edition.

### Function assertions

[Function assertions](https://timsong-cpp.github.io/cppwp/n5050/dcl.contract.func)
are evaluated by the callee. The translation unit providing the definition
selects the policy, including for indirect calls. Use consistent settings
for inline definitions in different units. The frontend retains the first
declaration's sequence when a definition omits it. Parameters and a
[result binding](https://timsong-cpp.github.io/cppwp/n5050/dcl.contract.res)
can be renamed. A postcondition that odr-uses a by-value parameter requires
a const parameter on every declaration. A coroutine cannot use such a
parameter in a postcondition because its replacement body drops top-level
qualifiers.

The [lowering pass](../src/front/lower_contract.cpp) checks preconditions
after initializing the parameters. On a normal return the result and
parameters remain available to the postconditions after local cleanup.
A destructor uses a separate entry point for checks that follow subobject
destruction. A coroutine checks the call that returns the return object.
Resuming it does not repeat the checks. A function that throws from its
body skips postconditions.

## Violation handling

The public [`<contracts>` header](../lib/c++/include/contracts) supplies
the reporting types and a way to call the default handler. A program can
replace the handler with one global definition, including in a separate
object file.

~~~cpp
#include <contracts>

void handle_contract_violation(const std::contracts::contract_violation& v) {
  if (v.detection_mode() ==
      std::contracts::detection_mode::evaluation_exception)
    throw;
  std::contracts::invoke_default_contract_violation_handler(v);
}
~~~

The exception that escaped the predicate is active for the duration of
the [handler](https://timsong-cpp.github.io/cppwp/n5050/basic.contract.handler).
An exception leaving the handler propagates out of the contracted function
for preconditions and postconditions, or from the assertion statement for
a block assertion. Normal exception specification rules apply.

The [violation object](https://timsong-cpp.github.io/cppwp/n5050/support.contract.violation)
has a nonvirtual destructor. Its lifetime ends when the handler exits.
Its comment contains the predicate after preprocessing. Its location
identifies the assertion, including for a precondition reached through
a function pointer. The [hosted default](../lib/c++/include/__cf/contract_handler)
writes the location, assertion kind, cause, function and predicate to
standard error. It reports at most the first 16 observed violations on
each thread. A terminating violation is always reported when it reaches
the hosted default. The freestanding default returns silently.

## Inspection and limits

`cfcpp --emit-ast -std=c++26 file.cpp` includes a `contracts` array on
each contracted function. Contract nodes report `assertion` as `pre`,
`post` or `assert`. A named result appears as `variable` on its postcondition.
The predicate is an expression child. Deferred specializations can retain
the predicate text before instantiation.

The redeclaration checks compare parameter positions, predicate tokens
and resolved names where available. The definition index compares
inherited predicates and resolved names for inline functions and
instantiated free function templates, including in ignore mode.
[Class definitions](../tests/conformance/cases/diagnostics/odr-member-contract.cpp)
also compare the predicate bindings on their member declarations.
[Saved indexes](../tests/modules.py) retain these comparisons when
the original translation units are unavailable. This check does not
cover arbitrary declaration-only pairs or every member template.

[Nested lambda parameters](../tests/conformance/cases/language/contract-lambda-shadow.cpp)
in ordinary and [generic lambdas](../tests/conformance/cases/diagnostics/contract-lambda-generic-shadow.cpp)
with a parameter clause no longer count as references to an outer
variable of the same name. The [negative case](../tests/conformance/cases/diagnostics/contract-lambda-shadow.cpp)
checks that shadowing cannot justify a predicate-only capture.
The [scope tests](../tests/conformance/cases/language/contract-lambda-bindings.cpp)
also cover nested assertions, explicit lambda template parameters, local
requirements and simple block declarations. An init-capture hides the
enclosing name inside the nested lambda. Its [initializer](../tests/conformance/cases/diagnostics/contract-nested-init-use.cpp)
can still name that enclosing variable.

[Selection and iteration variables](../tests/conformance/cases/language/contract-control-scope.cpp)
remain in scope through the controlled statement, including an
unbraced `else`. [Structured bindings and expansion variables](../tests/conformance/cases/language/contract-binding-scope.cpp)
also hide an outer name. A [range initializer](../tests/conformance/cases/language/contract-control-capture.cpp)
can still capture that outer name because it precedes the declaration's
[locus](https://timsong-cpp.github.io/cppwp/n5050/basic.scope.pdecl).
The capture scan is lexical and does not resolve every dependent
declarator, ambiguous type name or unevaluated operand. The handler
replacement uses the cfcpp C++ ABI.

Run `python3 tests/conformance/run.py --bin build/bin --filter '/contract-'`
for the clause tests. The frontend regression suite also exercises
the four modes, handler interposition in either link order and the JSON
syntax tree.
