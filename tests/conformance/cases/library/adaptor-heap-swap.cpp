/* cf-test
purpose = "Exchange comparator state together with the heap."
clauses = ["priqueue.special"]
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
struct Less {
  bool rev;
  bool operator()(int a, int b) const { return rev ? a > b : a < b; }
};
int main() {
  std::priority_queue<int, std::deque<int>, Less> q(Less{true}), r(Less{false});
  q.emplace(42);
  q.emplace(100);
  std::swap(q, r);
  r.push(63);
  return r.top();
}
