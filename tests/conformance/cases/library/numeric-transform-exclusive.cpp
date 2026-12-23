/* cf-test
purpose = "Exclude the last transformed element and keep the initial value untransformed."
clauses = ["transform.exclusive.scan"]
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
  int a[] = {4, 5, 6};
  auto p = std::transform_exclusive_scan(a, a + 3, a, 1, std::plus<>{},
                                         [](int x) { return x * x; });
  return p == a + 3 && a[0] == 1 && a[1] == 17 ? a[2] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
