/* cf-test
purpose = "Inspect size and emptiness after default construction."
clauses = ["queue.defn","stack.defn","priqueue.overview"]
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
  std::stack<int> s;
  std::priority_queue<int> p;
  return q.empty() && !q.size() && s.empty() && !s.size() && p.empty() &&
                 !p.size()
             ? 42
             : 1;
}
