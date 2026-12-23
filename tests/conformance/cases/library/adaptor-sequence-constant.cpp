/* cf-test
purpose = "Use a queue and a stack during constant evaluation."
clauses = ["queue.defn","stack.defn"]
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
constexpr int test() {
  std::queue<int> q;
  std::stack<int> s;
  q.emplace(20);
  s.emplace(22);
  return q.front() + s.top();
}
static_assert(test() == 42);
int main() { return test(); }
