/* cf-test
purpose = "Select comparator and allocator after a tagged range."
clauses = ["priqueue.cons.alloc"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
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
  int a[] = {54, 49, 42};
  std::priority_queue q(std::from_range, a, std::greater<int>{},
                        std::allocator<int>{});
  return q.top();
}
