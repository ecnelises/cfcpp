/* cf-test
purpose = "Reach input end for zero capacity and accept nth equal to end."
clauses = ["partial.sort.copy","alg.nth.element"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {42};
  int b[1]{};
  auto r = std::ranges::partial_sort_copy(a, a + 1, b, b);
  auto i = std::ranges::nth_element(a, a + 1);
  return r.in == a + 1 && r.out == b && i == a + 1 && b[0] == 0 ? 42 : 1;
}
