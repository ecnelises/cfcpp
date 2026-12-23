/* cf-test
purpose = "The common result category accounts for all element comparison types"
clauses = ["tuple.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::tuple<int, long> t{1, 2};
  std::tuple<long, double> u{1, 3};
  static_assert(std::same_as<decltype(t <=> u), std::partial_ordering>);
  return t < u && t != u ? 42 : 0;
}
