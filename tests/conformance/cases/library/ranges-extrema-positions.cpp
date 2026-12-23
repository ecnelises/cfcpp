/* cf-test
purpose = "Take the first minimum and last maximum in constant evaluation."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
constexpr int f() {
  int a[] = {2, 40, 2, 3, 40, 2};
  auto r = std::ranges::minmax_element(a);
  return r.min == a && r.max == a + 4 && std::ranges::max_element(a) == a + 1
             ? *r.min + *r.max
             : 1;
}
static_assert(f() == 42);
int main() { return f(); }
