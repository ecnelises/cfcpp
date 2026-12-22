/* cf-test
purpose = "Comparison objects agree on a strict total order for pointers to distinct live objects"
clauses = ["comparisons","range.cmp","comparisons.three.way"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  int x = 1, y = 2;
  auto l = std::less<>{};
  auto r = std::ranges::less{};
  bool b = l(&x, &y);
  return b != l(&y, &x) && b == r(&x, &y) &&
                 b == (std::compare_three_way{}(&x, &y) < 0)
             ? 42
             : 0;
}
