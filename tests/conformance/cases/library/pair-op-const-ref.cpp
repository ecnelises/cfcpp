/* cf-test
purpose = "A const pair of references can assign its referents from a temporary"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  int a = 1, b = 2;
  const std::pair<int &, int &> p(a, b);
  p = std::make_pair(40, 2);
  return a + b;
}
