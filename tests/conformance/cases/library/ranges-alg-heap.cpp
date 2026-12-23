/* cf-test
purpose = "Maintain and drain a heap using range overloads."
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
  std::ranges::make_heap(a, a + 3);
  std::ranges::push_heap(a);
  if (!std::ranges::is_heap(a) || a[0] != 42)
    return 1;
  std::ranges::pop_heap(a);
  std::ranges::sort_heap(a, a + 3);
  return std::ranges::is_sorted(a) ? a[3] : 2;
}
