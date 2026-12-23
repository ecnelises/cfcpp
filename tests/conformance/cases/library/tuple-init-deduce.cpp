/* cf-test
purpose = "Deduce both element types independently from values."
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
  std::tuple a(40, 2L);
  static_assert(std::is_same_v<decltype(a), std::tuple<int, long>>);
  return std::get<0>(a) + std::get<1>(a);
}
