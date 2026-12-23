/* cf-test
purpose = "Heapify an input sequence together with a moved container and allocator."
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
  int a[] = {21, 100, 71};
  std::deque<int> d{50, 21};
  std::priority_queue q(a, a + 3, std::greater<int>{}, std::move(d),
                        std::allocator<int>{});
  int x = q.top();
  q.pop();
  return q.size() == 4 ? x + q.top() : 1;
}
