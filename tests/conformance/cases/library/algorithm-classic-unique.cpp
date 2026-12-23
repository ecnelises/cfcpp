/* cf-test
purpose = "Respect an equivalence relation during compaction and copying."
clauses = ["alg.unique"]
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
  int a[] = {2, -2, 40, 40}, b[4];
  auto pred = [](int x, int y) { return x == y || x == -y; };
  auto p = std::unique_copy(a, a + 4, b, pred);
  auto q = std::unique(a, a + 4, pred);
  return p == b + 2 && q == a + 2 ? b[0] + a[1] : 1;
}
