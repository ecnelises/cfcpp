/* cf-test
purpose = "Swapping const pairs of references exchanges their referents"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  int a = 1, b = 1, x = 40, y = 2;
  const std::pair<int &, int &> p(a, b), q(x, y);
  std::swap(p, q);
  return a + b;
}
