/* cf-test
purpose = "Require a mutable generator for begin."
clauses = ["coro.generator.class"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <generator>
void f(const std::generator<int> &g) { g.begin(); } // cf-fail
