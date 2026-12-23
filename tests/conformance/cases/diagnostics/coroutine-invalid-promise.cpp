/* cf-test
purpose = "Require the selected promise type to be a class."
clauses = ["dcl.fct.def.coroutine"]
mode = "diagnose"
code = "E.coroutine.promise"
*/
#include <coroutine>
struct S {
  using promise_type = int;
};
S foo() { co_return; } // cf-fail
