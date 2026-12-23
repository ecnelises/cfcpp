/* cf-test
purpose = "Heapify and extend a range during constant evaluation."
clauses = ["priqueue.cons","priqueue.members"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
constexpr int f() {
  int a[] = {50, 42};
  std::priority_queue q(std::from_range, a, std::greater<int>{});
  int b[] = {100, 51};
  q.push_range(b);
  return q.top();
}
static_assert(f() == 42);
int main() { return f(); }
