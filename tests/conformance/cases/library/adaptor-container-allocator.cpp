/* cf-test
purpose = "Deduce sequence adaptors from container and allocator."
clauses = ["queue.cons.alloc","stack.cons.alloc"]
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
  std::deque<int> d{20, 22};
  std::queue q(d, std::allocator<int>{});
  std::stack s(std::move(d), std::allocator<int>{});
  return q.front() + s.top();
}
