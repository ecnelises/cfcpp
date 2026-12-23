/* cf-test
purpose = "Deduce copied heap storage from the fourth argument."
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
  int a[] = {42, 1};
  const std::deque<int> d{12, 34};
  std::priority_queue q(a, a + 2, std::less<int>{}, d, std::allocator<int>{});
  static_assert(
      std::is_same_v<decltype(q), std::priority_queue<int, std::deque<int>>>);
  return q.top();
}
