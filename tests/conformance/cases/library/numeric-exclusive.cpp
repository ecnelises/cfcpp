/* cf-test
purpose = "Produce exclusive prefixes before overwriting aliased inputs."
clauses = ["exclusive.scan"]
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
  int a[] = {10, 30, 50};
  auto p = std::exclusive_scan(a, a + 3, a, 2);
  return p == a + 3 && a[0] == 2 && a[1] == 12 ? a[2] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
