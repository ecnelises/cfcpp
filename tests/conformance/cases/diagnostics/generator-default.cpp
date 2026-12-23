/* cf-test
purpose = "Do not synthesize a default constructor for generator."
clauses = ["coro.generator.class"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <generator>
std::generator<int> g; // cf-fail
