/* cf-test
purpose = "Tuple comparisons are constant expressions when the elements allow it"
clauses = ["tuple.rel","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  constexpr std::tuple<int> r(42);
  constexpr auto t = std::make_tuple(1);
  static_assert(r > t);
  return std::get<0>(r);
}
