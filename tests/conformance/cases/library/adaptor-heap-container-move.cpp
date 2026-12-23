/* cf-test
purpose = "Move existing heap storage with a new allocator."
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
  std::vector<int> v{50, 42, 99};
  std::priority_queue q(std::greater<int>{}, std::move(v),
                        std::allocator<int>{});
  return q.top();
}
