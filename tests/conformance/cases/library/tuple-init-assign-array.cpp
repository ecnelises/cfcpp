/* cf-test
purpose = "Assign an array into tied variables in index order."
clauses = ["tuple.assign"]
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
  int a = 0, b = 0;
  std::tie(a, b) = std::array<int, 2>{40, 2};
  return a + b;
}
