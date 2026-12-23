/* cf-test
purpose = "Check last-in first-out order across a pop."
clauses = ["stack.defn"]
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
  std::stack<int> s;
  s.push(20);
  s.emplace(22);
  int n = s.top();
  s.pop();
  return n + s.top();
}
