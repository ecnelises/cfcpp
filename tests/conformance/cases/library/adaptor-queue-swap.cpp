/* cf-test
purpose = "Exchange two queues by nonmember swap."
clauses = ["queue.special"]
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
  std::queue<int> q, r;
  r.push(42);
  std::swap(q, r);
  return q.front();
}
