/* cf-test
purpose = "Reject copying a generator iterator."
clauses = ["coro.generator.iterator"]
mode = "diagnose"
code = "E.copy.deleted"
years = [23,26]
*/
#include <generator>
void f(std::generator<int> &g) {
  auto i = g.begin();
  auto j = i; // cf-fail
}
