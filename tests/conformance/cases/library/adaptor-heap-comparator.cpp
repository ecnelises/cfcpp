/* cf-test
purpose = "Deduce a nondefault priority queue comparator."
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
  int a[] = {42, 44, 43};
  std::priority_queue q(a, a + 3, std::greater<int>{});
  static_assert(std::is_same_v<decltype(q)::value_compare, std::greater<int>>);
  return q.top();
}
