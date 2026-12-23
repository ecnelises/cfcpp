/* cf-test
purpose = "Exchange and compare queues at compile time."
clauses = ["queue.ops","queue.special"]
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
  std::queue<int> x, y;
  x.emplace(20);
  y.push(22);
  x.swap(y);
  return x > y ? x.front() + y.front() : 1;
}
static_assert(f() == 42);
int main() { return f(); }
