/* cf-test
purpose = "Use a projected comparison to replace the whole record."
clauses = ["alg.replace"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct V {
  int x;
};
int main() {
  V a[] = {{20}, {2}};
  auto i = std::ranges::replace(a, 20, V{40}, &V::x);
  return i == a + 2 ? a[0].x + a[1].x : 1;
}
