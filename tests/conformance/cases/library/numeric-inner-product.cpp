/* cf-test
purpose = "Accumulate pair products in input order with a movable left operand."
clauses = ["inner.product"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
constexpr int a[] = {1, 2, 3};
constexpr int b[] = {2, 5, 10};
static_assert(std::inner_product(a, a + 3, b, 0) == 42);
int main() {
  return std::inner_product(
      a, a + 3, b, 0, [](int &&s, int v) { return s + v; },
      [](int x, int y) { return x * y; });
}
