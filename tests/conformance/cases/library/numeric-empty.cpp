/* cf-test
purpose = "Avoid reads or writes when both endpoints coincide for scans, sums and products."
clauses = ["partial.sum","adjacent.difference","exclusive.scan","inclusive.scan","inner.product"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
constexpr int f() {
  int a = 42;
  int *p = &a;
  return std::partial_sum(p, p, p) == p &&
                 std::adjacent_difference(p, p, p) == p &&
                 std::exclusive_scan(p, p, p, 9) == p &&
                 std::inclusive_scan(p, p, p) == p &&
                 std::inner_product(p, p, p, 7) == 7
             ? a
             : 1;
}
static_assert(f() == 42);
int main() { return f(); }
