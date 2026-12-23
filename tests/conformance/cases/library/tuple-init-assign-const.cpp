/* cf-test
purpose = "Assign through a const tuple of mutable references from a tuple of the same type."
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
  int a = 0, b = 0, x = 40, y = 2;
  const auto p = std::tie(a, b);
  p = std::tie(x, y);
  x = 0;
  return a + b;
}
