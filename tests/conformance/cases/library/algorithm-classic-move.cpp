/* cf-test
purpose = "Transfer unique ownership in both directions with ordinary algorithms."
clauses = ["alg.move"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
#include <memory>
int main() {
  std::unique_ptr<int> a[3];
  a[0] = std::make_unique<int>(42);
  auto p = std::move(a, a + 1, a + 1);
  auto q = std::move_backward(a + 1, p, a + 3);
  return !a[0] && !a[1] && q == a + 2 ? *q[0] : 1;
}
