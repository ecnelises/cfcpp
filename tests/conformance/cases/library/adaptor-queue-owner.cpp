/* cf-test
purpose = "Transfer exclusive ownership through a queue."
clauses = ["queue.defn"]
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
  std::queue<std::unique_ptr<int>> q;
  auto p = std::make_unique<int>(20);
  q.push(std::move(p));
  q.emplace(new int(22));
  int n = *q.front();
  q.pop();
  return !p ? n + *q.front() : 0;
}
