/* cf-test
purpose = "A ref-qualified member function requires an lvalue object in the expanded tuple"
clauses = ["tuple.apply","meta.rel"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
struct X {
  int x;
  int plus(int b) & noexcept { return x + b; }
};
using F = decltype(&X::plus);
using P = std::tuple<X &, int>;
static_assert(std::is_applicable_v<F, P>);
static_assert(!std::is_applicable_v<F, std::tuple<X, int>>);
int main() {
  X x{40};
  return std::apply(&X::plus, P(x, 2));
}
