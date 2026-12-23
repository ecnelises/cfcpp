/* cf-test
purpose = "Combine pair and range construction at compile time."
clauses = ["queue.cons","stack.cons"]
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
  int a[] = {20, 22};
  std::queue q(std::from_range, a);
  std::stack s(a, a + 2);
  return q.front() + s.top();
}
static_assert(f() == 42);
int main() { return f(); }
