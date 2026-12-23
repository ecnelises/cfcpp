/* cf-test
purpose = "Use a custom equality predicate on ranges of opposite signs."
clauses = ["alg.equal"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int a[] = {2, 40}, b[] = {2, -40};
  auto eq = [](int x, int y) { return x == y || x == -y; };
  auto p = std::mismatch(a, a + 2, b, eq);
  return p.first == a + 2 && std::equal(a, a + 2, b, b + 2, eq) &&
                 std::equal(a, a + 2, b, eq)
             ? 42
             : 1;
}
