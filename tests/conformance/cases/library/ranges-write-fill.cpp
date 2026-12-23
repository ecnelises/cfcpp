/* cf-test
purpose = "Fill a bounded range and a counted prefix in constant evaluation."
clauses = ["alg.fill"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[4]{};
  auto p = std::ranges::fill_n(a, 2, 20);
  auto q = std::ranges::fill(p, a + 4, 1);
  return q == a + 4 ? a[0] + a[1] + a[2] + a[3] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
