/* cf-test
purpose = "Order records by a projected data member."
clauses = ["sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct P {
  int k;
  int val;
};
int main() {
  P a[] = {{2, 2}, {1, 40}, {9, 0}};
  std::ranges::sort(a, {}, &P::k);
  return std::ranges::is_sorted(a, {}, &P::k) ? a[0].val + a[1].val : 1;
}
