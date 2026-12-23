/* cf-test
purpose = "Reject a coroutine constructor."
clauses = ["dcl.fct.def.coroutine"]
mode = "diagnose"
code = "E.coroutine.context"
*/
#include <coroutine>
struct S {
  S() { co_return; } // cf-fail
};
