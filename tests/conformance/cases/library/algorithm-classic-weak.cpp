/* cf-test
purpose = "Use the requested category for a comparison decided by length."
clauses = ["alg.three.way"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int a[] = {2, 40}, b[] = {2, 40, 5};
  auto c = std::lexicographical_compare_three_way(
      a, a + 2, b, b + 3,
      [](int a, int b) -> std::weak_ordering { return a <=> b; });
  static_assert(std::is_same_v<decltype(c), std::weak_ordering>);
  return c < 0 ? 42 : 1;
}
