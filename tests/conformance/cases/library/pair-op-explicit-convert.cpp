/* cf-test
purpose = "An explicit converting pair constructor participates only in direct construction"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  explicit X(int x) : n(x) {}
};
using S = std::pair<int, int>;
using D = std::pair<X, int>;
static_assert(std::is_constructible_v<D, S>);
static_assert(!std::is_convertible_v<S, D>);
int main() { return 42; }
