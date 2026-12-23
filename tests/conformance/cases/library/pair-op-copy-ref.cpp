/* cf-test
purpose = "Assignment preserves existing reference bindings while updating the referents"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  int a = 1, b = 1, x = 40, y = 2;
  std::pair<int &, int &> p(a, b);
  std::pair<int &, int &> q(x, y);
  p = q;
  x = 0;
  y = 0;
  return a + b;
}
