/* cf-test
purpose = "Select the two smallest values for a sorted prefix."
clauses = ["partial.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {90, 40, 80, 2, 70};
  auto e = std::ranges::partial_sort(a, a + 2);
  return e == a + 5 && a[0] == 2 ? a[0] + a[1] : 1;
}
