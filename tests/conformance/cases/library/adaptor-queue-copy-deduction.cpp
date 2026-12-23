/* cf-test
purpose = "Retain queue type on allocator-extended copy deduction."
clauses = ["queue.cons.alloc","over.match.class.deduct"]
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
  x.push(42);
  std::queue y(x, a);
  static_assert(std::is_same_v<decltype(y), std::queue<int>>);
  return y.front();
}
