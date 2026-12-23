/* cf-test
purpose = "A const pair of references is assignable from a two-element array"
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
  int a = 1, b = 1;
  std::array<int, 2> s{40, 2};
  const std::pair<int &, int &> p(a, b);
  p = s;
  return a + b;
}
