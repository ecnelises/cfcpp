/* cf-test
purpose = "An empty array and tuple interoperate for construction, assignment and comparison."
clauses = ["tuple.cnstr","tuple.assign","tuple.rel"]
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
  std::array<int, 0> a{};
  std::tuple<> t(a);
  t = a;
  return t == a ? 42 : 0;
}
