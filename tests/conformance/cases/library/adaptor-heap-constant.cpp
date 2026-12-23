/* cf-test
purpose = "Pop a priority queue during constant evaluation."
clauses = ["priqueue.members"]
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
  std::priority_queue<int> q;
  q.emplace(42);
  q.emplace(1);
  q.emplace(57);
  q.pop();
  return q.top();
}
static_assert(f() == 42);
int main() { return f(); }
