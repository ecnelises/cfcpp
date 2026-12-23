/* cf-test
purpose = "Lexicographic comparisons include all elements of equal prefixes"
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
  auto a = std::make_tuple(1, 42);
  auto b = std::make_tuple(1, 41);
  return a > b && a != b && a == a ? 42 : 0;
}
