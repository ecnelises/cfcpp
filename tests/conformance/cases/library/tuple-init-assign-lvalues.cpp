/* cf-test
purpose = "Copy assignment of tied variables replaces their values without rebinding."
clauses = ["tuple.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  int a = 1, b = 2, x = 40, y = 2;
  auto t = std::tie(a, b);
  auto u = std::tie(x, y);
  t = u;
  x = 0;
  return a + b;
}
