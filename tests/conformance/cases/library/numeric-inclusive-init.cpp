/* cf-test
purpose = "Include the supplied initial factor in every inclusive prefix."
clauses = ["inclusive.scan"]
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
  int a[] = {3, 7};
  auto p = std::inclusive_scan(a, a + 2, a, std::multiplies<>{}, 2);
  return p == a + 2 && a[0] == 6 ? a[1] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
