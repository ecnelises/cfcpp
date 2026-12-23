/* cf-test
purpose = "Inspect protected storage and comparator through a derived type."
clauses = ["priqueue.overview"]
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
struct Q : std::priority_queue<int> {
  int check() { return comp(c[1], c[0]) ? c[0] + c[1] : 1; }
};
int main() {
  Q q;
  q.push(20);
  q.push(22);
  return q.check();
}
