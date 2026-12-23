/* cf-test
purpose = "Disallow generic element delegation from int lvalues to int rvalue references."
clauses = ["coro.generator.promise"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  int x[] = {1, 2};
  co_yield std::ranges::elements_of(x); // cf-fail
}
