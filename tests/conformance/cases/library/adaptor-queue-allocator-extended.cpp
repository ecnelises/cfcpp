/* cf-test
purpose = "Copy and move a queue with an explicit allocator."
clauses = ["queue.cons.alloc"]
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
  std::allocator<int> a;
  std::queue<int> x;
  x.push(20);
  x.push(22);
  std::queue<int> y(x, a);
  std::queue<int> z(std::move(y), a);
  return z.front() + z.back();
}
