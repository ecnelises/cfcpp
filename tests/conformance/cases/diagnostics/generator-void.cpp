/* cf-test
purpose = "Reject a reference type that cannot be formed."
clauses = ["coro.generator.class"]
mode = "diagnose"
code = "E.static_assert"
years = [23,26]
*/
#include <generator>
std::generator<void> f() { co_return; } // cf-fail
