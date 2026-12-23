/* cf-test
purpose = "Filter copied elements by value and by predicate."
clauses = ["alg.remove"]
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
  int a[] = {1, 2, 3}, b[3], c[3];
  std::replace_copy_if(a, a + 3, b, [](int i) { return i == 1; }, 40);
  auto x = std::remove_copy(b, b + 3, c, 3);
  auto y = std::remove_copy_if(b, b + 3, a, [](int x) { return x % 2; });
  return x == c + 2 && y == a + 2 ? c[0] + a[1] : 1;
}
