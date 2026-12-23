/* cf-test
purpose = "Keep the previous value while overwriting adjacent differences in place."
clauses = ["adjacent.difference"]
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
  int a[] = {4, 9, 51};
  auto p = std::adjacent_difference(
      a, a + 3, a, [](int &now, int &&prev) { return now - prev; });
  return p == a + 3 && a[0] == 4 && a[1] == 5 ? a[2] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
