/* cf-test
purpose = "Forbid copying generator ownership."
clauses = ["coro.generator.class"]
mode = "diagnose"
code = "E.copy.deleted"
years = [23,26]
*/
#include <generator>
void f(std::generator<int> &g) { auto h = g; } // cf-fail
