/* cf-test
purpose = "Require an unqualified generator value type."
clauses = ["coro.generator.class"]
mode = "diagnose"
code = "E.static_assert"
years = [23,26]
*/
#include <generator>
static_assert(sizeof(std::generator<int, const int>) > 0); // cf-fail
