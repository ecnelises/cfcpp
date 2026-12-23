/* cf-test
purpose = "The tuple invocation traits expose the result and exception specification of a free function"
clauses = ["meta.rel","meta.trans.other","tuple.apply"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
int plus(int x, int y) noexcept { return x + y; }
using P = std::tuple<int, int>;
static_assert(std::is_applicable_v<decltype(plus), P>);
static_assert(std::is_nothrow_applicable_v<decltype(plus), P>);
static_assert(std::is_same_v<std::apply_result_t<decltype(plus), P>, int>);
int main() {
  P p(40, 2);
  return std::apply(plus, p);
}
