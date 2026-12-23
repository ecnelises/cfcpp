/* cf-test
purpose = "Consume a single-pass coroutine sequence exactly once per adaptor."
clauses = ["queue.cons","stack.mod"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202,__cpp_lib_generator = 202207}
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
#include <generator>
std::generator<int> g() {
  co_yield 20;
  co_yield 22;
}
int main() {
  std::queue<int> q(std::from_range, g());
  std::stack<int> s;
  s.push_range(g());
  return q.front() + s.top();
}
