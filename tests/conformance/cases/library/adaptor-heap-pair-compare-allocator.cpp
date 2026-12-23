/* cf-test
purpose = "Select comparator and allocator after an iterator pair."
clauses = ["priqueue.cons.alloc"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_adaptor_iterator_pair_constructor = 202106}
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
int main() {
  int a[] = {51, 42, 65};
  std::priority_queue q(a, a + 3, std::greater<int>{}, std::allocator<int>{});
  return q.top();
}
