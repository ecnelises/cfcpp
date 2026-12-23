/* cf-test
purpose = "Const copy assignment through reference elements writes the original objects"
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
  int a = 1, b = 1, x = 40, y = 2;
  const std::pair<int &, int &> p(a, b), q(x, y);
  p = q;
  x = 0;
  y = 0;
  return a + b;
}
