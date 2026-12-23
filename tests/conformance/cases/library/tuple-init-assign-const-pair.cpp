/* cf-test
purpose = "A const tuple of mutable references accepts a pair assignment."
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
int main() {
  int a = 0, b = 0;
  const auto p = std::tie(a, b);
  p = std::pair(40, 2);
  return a + b;
}
