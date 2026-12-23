/* cf-test
purpose = "Preserve the input reference for an equivalent projected boundary."
clauses = ["alg.clamp"]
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
  V lo{2}, hi{40}, x{40}, y{1};
  auto p = &std::ranges::clamp(x, lo, hi, {}, &V::x);
  auto q = &std::ranges::clamp(y, lo, hi, {}, &V::x);
  return p == &x && q == &lo ? p->x + q->x : 1;
}
