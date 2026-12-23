/* cf-test
purpose = "Deduce an allocator in place of the optional comparator."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <memory>
#include <type_traits>
int main() {
  int a[] = {22, 20};
  std::set s(a, a + 2, std::allocator<int>{});
  static_assert(std::is_same_v<decltype(s), std::set<int>>);
  return *s.begin() + *s.rbegin();
}
