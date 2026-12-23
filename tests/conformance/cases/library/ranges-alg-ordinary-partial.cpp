/* cf-test
purpose = "Apply reversed ordering to ordinary partial_sort."
clauses = ["partial.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <functional>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2, 9, 5};
  std::partial_sort(a, a + 2, a + 4, std::greater<>());
  return a[0] == 40 && a[1] == 9 && std::is_sorted(a, a + 2, std::greater<>())
             ? 42
             : 1;
}
