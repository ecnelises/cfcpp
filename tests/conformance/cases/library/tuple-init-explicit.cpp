/* cf-test
purpose = "Wrapping an explicitly constructed element requires direct initialization."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  explicit X(int a) : n(a) {}
};
static_assert(!std::is_convertible_v<int, std::tuple<X>>);
int main() {
  std::tuple<X> x(42);
  return std::get<0>(x).n;
}
