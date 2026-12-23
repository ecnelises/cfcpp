/* cf-test
purpose = "Construct a pair from a tuple holding two elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
#include <tuple>
int main() {
  auto t = std::make_tuple(40, 2);
  std::pair<int, int> p(t);
  return p.first + p.second;
}
