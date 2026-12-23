/* cf-test
purpose = "Preserve overlapping inputs while copying to the right."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2, 0};
  auto r = std::ranges::copy_backward(a, a + 2, a + 3);
  return r.in == a + 2 && r.out == a + 1 ? a[1] + a[2] : 1;
}
