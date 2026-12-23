/* cf-test
purpose = "Reject assignment through a priority queue top accessor."
clauses = ["priqueue.overview"]
mode = "diagnose"
code = "E.type.modify"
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
  std::priority_queue<int> p;
  p.push(1);
  p.top() = 2; // cf-fail
}
