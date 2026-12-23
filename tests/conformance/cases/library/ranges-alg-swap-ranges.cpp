/* cf-test
purpose = "Stop exchanging elements at the end of the shorter range."
clauses = ["alg.swap"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2, 6};
  int b[] = {1, 2};
  auto r = std::ranges::swap_ranges(a, b);
  return r.in1 == a + 2 && r.in2 == b + 2 && a[2] == 6 ? b[0] + b[1] : 1;
}
