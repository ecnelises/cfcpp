/* cf-test
purpose = "Combine sorted adjacent subranges of unequal lengths."
clauses = ["alg.merge"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 40, 1, 30, 99};
  std::inplace_merge(a, a + 2, a + 5);
  return std::is_sorted(a, a + 5) ? a[1] + a[3] : 1;
}
