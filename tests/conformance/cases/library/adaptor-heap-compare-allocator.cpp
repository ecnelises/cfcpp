/* cf-test
purpose = "Supply a comparator and allocator without initial elements."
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
  std::priority_queue<int> q(std::less<int>{}, std::allocator<int>{});
  q.emplace(42);
  q.push(41);
  return q.top();
}
