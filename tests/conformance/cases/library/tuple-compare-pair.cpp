/* cf-test
purpose = "A pair and a tuple compare in both argument orders"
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
int main() {
  auto t = std::make_tuple(20, 22);
  auto p = std::make_pair(20, 22);
  return t == p && p == t && (p <=> t) == 0 ? 42 : 0;
}
