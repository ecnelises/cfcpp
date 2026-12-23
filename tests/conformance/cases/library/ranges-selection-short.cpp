/* cf-test
purpose = "Return the actual output end for a shorter descending input."
clauses = ["partial.sort.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {1, 2, 40}, b[5];
  auto end = std::partial_sort_copy(a, a + 3, b, b + 5, std::greater<>{});
  return end == b + 3 && b[0] == 40 ? b[0] + b[1] : 1;
}
