/* cf-test
purpose = "An rvalue array supplies implicit conversions for both elements"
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
  std::pair<long, long> p = std::array<int, 2>{40, 2};
  return p.first + p.second;
}
