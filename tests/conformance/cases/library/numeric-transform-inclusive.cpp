/* cf-test
purpose = "Include the first transformed input with and without an explicit initial value."
clauses = ["transform.inclusive.scan"]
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
  int a[] = {4, 5};
  int b[2];
  auto square = [](int x) { return x * x; };
  auto p = std::transform_inclusive_scan(a, a + 2, b, std::plus<>{}, square);
  if (p != b + 2 || b[0] != 16 || b[1] != 41)
    return 1;
  std::transform_inclusive_scan(a, a + 2, a, std::plus<>{}, square, 1);
  return a[0] == 17 ? a[1] : 2;
}
static_assert(f() == 42);
int main() { return f(); }
