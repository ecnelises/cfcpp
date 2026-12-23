/* cf-test
purpose = "Retain independent heap storage with allocator extension."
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
  std::allocator<int> a;
  std::priority_queue<int> q(a);
  q.push(42);
  std::priority_queue<int> r(q, a);
  q.pop();
  return r.top();
}
