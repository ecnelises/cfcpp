/* cf-test
purpose = "Construct a multiset from a single-pass generator."
clauses = ["multiset.cons","coro.generator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_generator = 202207,__cpp_lib_containers_ranges = 202202}
*/
#include <set>
#include <generator>
std::generator<int> g() {
  co_yield 22;
  co_yield 20;
  co_yield 20;
}
int main() {
  std::multiset<int> s(std::from_range, g());
  return s.size() == 3 ? *s.begin() + *s.rbegin() : 1;
}
