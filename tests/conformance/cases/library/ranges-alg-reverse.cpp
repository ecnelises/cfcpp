/* cf-test
purpose = "Return end positions from reversal and reverse copying."
clauses = ["alg.reverse"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 5};
  auto e = std::ranges::reverse(a);
  int b[3];
  auto r = std::ranges::reverse_copy(a, b);
  return e == a + 3 && r.in == e && r.out == b + 3 && a[2] == 2 ? b[0] + b[1]
                                                                : 1;
}
