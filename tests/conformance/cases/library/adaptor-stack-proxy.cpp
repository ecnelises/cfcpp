/* cf-test
purpose = "Support a proxy reference from a packed boolean container."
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
  std::stack<bool, std::vector<bool>> s;
  s.emplace(false);
  s.top() = true;
  return s.top() ? 42 : 1;
}
