/* cf-test
purpose = "Reverse mixed operands can use an ADL comparison with an array"
clauses = ["tuple.rel"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
#include <array>
int main() {
  auto t = std::make_tuple(1, 42);
  std::array a{1, 41};
  return t > a && a < t && a != t ? 42 : 0;
}
