/* cf-test
purpose = "Replace the input iterator with dangling for a temporary owning range."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>
int main() {
  int a[2];
  auto r = std::ranges::copy(std::vector<int>{40, 2}, a);
  static_assert(std::is_same_v<decltype(r.in), std::ranges::dangling>);
  return r.out == a + 2 ? a[0] + a[1] : 1;
}
