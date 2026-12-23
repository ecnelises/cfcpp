/* cf-test
purpose = "Maintain and drain a heap using ordinary iterator pairs."
clauses = ["make.heap","push.heap","pop.heap","sort.heap"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40, 1, 42};
  std::make_heap(a, a + 3);
  std::push_heap(a, a + 4);
  if (!std::is_heap(a, a + 4) || a[0] != 42)
    return 1;
  std::pop_heap(a, a + 4);
  std::sort_heap(a, a + 3);
  return std::is_sorted(a, a + 4) ? a[3] : 2;
}
