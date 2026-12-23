/* cf-test
purpose = "Select a constant median through multiple compacted groups."
clauses = ["alg.nth.element"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[] = {8,  40, 60, 1,  44, 42, 9,  13, 72, 41, 5,
             23, 88, 62, 55, 15, 24, 95, 70, 45, 76};
  auto r = std::ranges::nth_element(a, a + 10);
  return r == a + 21 ? a[10] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
