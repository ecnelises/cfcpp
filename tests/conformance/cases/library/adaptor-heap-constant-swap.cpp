/* cf-test
purpose = "Exchange priority queues during constant evaluation."
clauses = ["priqueue.special"]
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
  std::priority_queue<int> q, r;
  q.emplace(42);
  q.push(41);
  swap(q, r);
  return r.top();
}
static_assert(f() == 42);
int main() { return f(); }
