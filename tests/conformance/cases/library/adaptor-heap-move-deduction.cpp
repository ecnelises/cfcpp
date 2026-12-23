/* cf-test
purpose = "Deduce the original heap container and comparator on move."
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
  std::priority_queue<int, std::deque<int>, std::greater<int>> x;
  x.push(42);
  x.push(99);
  std::priority_queue y(std::move(x), a);
  static_assert(
      std::is_same_v<decltype(y), std::priority_queue<int, std::deque<int>,
                                                      std::greater<int>>>);
  return y.top();
}
