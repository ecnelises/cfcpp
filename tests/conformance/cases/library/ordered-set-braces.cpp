/* cf-test
purpose = "Deduce a set with default comparator and allocator from braces."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <type_traits>
int main() {
  std::set s{22, 20, 22};
  static_assert(std::is_same_v<decltype(s), std::set<int>>);
  return *s.begin() + *s.rbegin();
}
