/* cf-test
purpose = "An await expression cannot suspend a predicate."
clauses = ["expr.await", "basic.contract.eval"]
mode = "diagnose"
code = "E.contract.suspend"
years = [26]
*/
#include <coroutine>
void f() pre((co_await std::suspend_never{}, true)); // cf-fail
