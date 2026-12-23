/* cf-test
purpose = "Construct from a comparator, deque and allocator."
clauses = ["priqueue.cons.alloc"]
mode = "run"
result = 42
hosted = true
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
  std::deque<int> d{42, 51};
  std::priority_queue q(std::greater<int>{}, d, std::allocator<int>{});
  return q.top();
}
