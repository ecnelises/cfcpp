/* cf-test
purpose = "An rvalue pair converts implicitly when both elements do."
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
  std::tuple<long, int> t = std::pair(40, 2);
  return std::get<0>(t) + std::get<1>(t);
}
