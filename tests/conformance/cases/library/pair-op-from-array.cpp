/* cf-test
purpose = "Assign a pair from an array holding two elements"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
#include <array>
int main() {
  std::array<int, 2> a{40, 2};
  std::pair<int, int> p;
  p = a;
  return p.first + p.second;
}
