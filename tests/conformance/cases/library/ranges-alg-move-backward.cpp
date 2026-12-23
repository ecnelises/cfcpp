/* cf-test
purpose = "Move ownership backwards into overlapping destination storage."
clauses = ["alg.move"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::unique_ptr<int> a[2];
  a[0] = std::make_unique<int>(42);
  auto r = std::ranges::move_backward(a, a + 1, a + 2);
  return !a[0] && r.out == a + 1 ? *a[1] : 1;
}
