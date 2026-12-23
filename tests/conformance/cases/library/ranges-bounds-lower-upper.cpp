/* cf-test
purpose = "Identify both boundaries of a run of equal keys in a constant expression."
clauses = ["lower.bound","upper.bound"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[] = {2, 40, 40, 41};
  auto x = std::ranges::lower_bound(a, 40);
  auto y = std::ranges::upper_bound(a, 40);
  return x == a + 1 && y == a + 3 ? *x + int(y - x) : 1;
}
static_assert(f() == 42);
int main() { return f(); }
