/* cf-test
purpose = "Check queue value semantics across copy and move."
clauses = ["queue.cons"]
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
  std::queue<int> a;
  a.push(20);
  a.push(22);
  auto b = a;
  a.front() = 1;
  std::queue<int> c = std::move(b);
  return c.front() + c.back();
}
