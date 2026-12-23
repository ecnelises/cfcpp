/* cf-test
purpose = "Deduce the two element types from a pair."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair p(40, 2);
  std::tuple t(p);
  static_assert(std::is_same_v<decltype(t), std::tuple<int, int>>);
  return std::get<0>(t) + std::get<1>(t);
}
