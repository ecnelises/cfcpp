/* cf-test
purpose = "Sort an array at compile time and return its end."
clauses = ["sort","is.sorted"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
constexpr int f() {
  int a[] = {7, 3, 42, 2, 6, 8};
  auto e = std::ranges::sort(a);
  return e == a + 6 && std::ranges::is_sorted(a) ? a[5] : 1;
}
static_assert(f() == 42);
int main() { return f(); }
