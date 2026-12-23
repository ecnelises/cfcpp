/* cf-test
purpose = "Require a coroutine_traits specialization with a promise_type member."
clauses = ["dcl.fct.def.coroutine"]
mode = "diagnose"
code = "E.coroutine.promise"
*/
#include <coroutine>
struct S {};
S foo() { co_return; } // cf-fail
