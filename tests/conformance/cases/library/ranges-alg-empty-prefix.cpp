/* cf-test
purpose = "Permit an empty output prefix and an empty heap."
clauses = ["partial.sort","make.heap"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40};
  auto e = std::ranges::partial_sort(a, a);
  std::ranges::make_heap(a, a);
  std::sort_heap(a, a);
  return e == a + 2 && std::ranges::is_sorted(a, a) &&
                 std::ranges::is_heap(a, a)
             ? a[0] + a[1]
             : 1;
}
