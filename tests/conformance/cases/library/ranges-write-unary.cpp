/* cf-test
purpose = "Transform projected data members into a scalar destination."
clauses = ["alg.transform"]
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
  V a[] = {{19}, {21}};
  int b[2];
  auto r = std::ranges::transform(a, b, [](int x) { return x + 1; }, &V::x);
  return r.in == a + 2 && r.out == b + 2 ? b[0] + b[1] : 1;
}
