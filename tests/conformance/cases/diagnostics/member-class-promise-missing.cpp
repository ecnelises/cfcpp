/* cf-test
purpose = "A declaration with no definition still cannot provide a complete coroutine promise."
clauses = ["temp.inst", "dcl.fct.def.coroutine"]
mode = "diagnose"
code = "E.coroutine.promise"
*/
#include <coroutine>
template<class T> struct Task { struct promise_type; };
Task<int> f() { co_return; } // cf-fail
