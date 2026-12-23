/* cf-test
purpose = "Deduce an allocator-extended copy of a priority queue."
clauses = ["priqueue.cons.alloc","over.match.class.deduct"]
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
  std::priority_queue<int> x;
  x.push(42);
  std::priority_queue y(x, a);
  static_assert(std::is_same_v<decltype(y), std::priority_queue<int>>);
  return y.top();
}
