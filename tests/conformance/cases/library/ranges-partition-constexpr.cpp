/* cf-test
purpose = "Stably partition a local array in a C++26 constant expression."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[] = {1, 40, 2, 3, 5};
  auto r = std::ranges::stable_partition(a, [](int x) { return x % 2 == 0; });
  return r.begin() == a + 2 && a[0] == 40 && a[2] == 1 ? a[0] + a[1] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
