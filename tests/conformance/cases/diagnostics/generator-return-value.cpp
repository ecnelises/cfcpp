/* cf-test
purpose = "A generator coroutine has no return_value protocol."
clauses = ["coro.generator.promise"]
mode = "diagnose"
code = "E.lookup.member"
years = [23,26]
*/
#include <generator>
std::generator<int> f() { co_return 1; } // cf-fail
