/* cf-test
purpose = "The pair-like constructor can preserve lvalue array element references"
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
  std::array<int, 2> s{40, 2};
  std::pair<int &, int &> p(s);
  p.first = 39;
  p.second += 1;
  return s[0] + s[1];
}
