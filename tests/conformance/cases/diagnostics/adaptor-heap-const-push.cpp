/* cf-test
purpose = "Forbid push through a const priority queue."
clauses = ["priqueue.members"]
mode = "diagnose"
code = "E.overload.none"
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
  const std::priority_queue<int> p;
  p.push(42); // cf-fail
}
