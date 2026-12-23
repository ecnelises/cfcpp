/* cf-test
purpose = "Deduce a multiset from a tagged range."
clauses = ["multiset.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <set>
#include <type_traits>
int main() {
  int a[] = {22, 20};
  std::multiset s(std::from_range, a);
  static_assert(std::is_same_v<decltype(s), std::multiset<int>>);
  return *s.begin() + *s.rbegin();
}
