/* cf-test
purpose = "An lvalue generator cannot directly yield a prvalue."
clauses = ["coro.generator.promise"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <generator>
std::generator<int &> f() { co_yield 1; } // cf-fail
