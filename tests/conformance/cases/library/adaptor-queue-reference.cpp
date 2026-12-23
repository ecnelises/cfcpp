/* cf-test
purpose = "Return a mutable reference from emplacement and observe it through a const queue."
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
  std::queue<int> q;
  auto &n = q.emplace(40);
  n += 2;
  const auto &c = q;
  static_assert(std::is_same_v<decltype(c.front()), const int &>);
  return c.front();
}
