/* cf-test
purpose = "Deduce a unique key type from two iterators."
clauses = ["unord.set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
#include <type_traits>
int main() {
  int a[] = {22, 20, 20};
  std::unordered_set s(a, a + 3);
  static_assert(std::is_same_v<decltype(s), std::unordered_set<int>>);
  return *s.find(20) + *s.find(22);
}
