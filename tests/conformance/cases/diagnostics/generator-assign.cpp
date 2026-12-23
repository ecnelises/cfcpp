/* cf-test
purpose = "Require an rvalue to transfer generator ownership."
clauses = ["coro.generator.class"]
mode = "diagnose"
code = "E.copy.deleted"
years = [23,26]
*/
#include <generator>
void f(std::generator<int> &a, std::generator<int> &b) { a = b; } // cf-fail
