/* cf-test
purpose = "Deduce default priority queue parameters from iterators."
clauses = ["priqueue.overview"]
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
  int a[] = {20, 42, 22};
  std::priority_queue q(a, a + 3);
  static_assert(std::is_same_v<decltype(q), std::priority_queue<int>>);
  return q.top();
}
