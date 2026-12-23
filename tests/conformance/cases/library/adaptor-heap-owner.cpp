/* cf-test
purpose = "Maintain a heap of move-only objects."
clauses = ["priqueue.members"]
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
using P = std::unique_ptr<int>;
struct F {
  bool operator()(const P &a, const P &b) const { return *a < *b; }
};
int main() {
  std::priority_queue<P, std::vector<P>, F> q;
  q.emplace(new int(20));
  q.push(std::make_unique<int>(22));
  int n = *q.top();
  q.pop();
  return n + *q.top();
}
