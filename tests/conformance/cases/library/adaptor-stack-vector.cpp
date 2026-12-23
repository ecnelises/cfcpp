/* cf-test
purpose = "Select a vector and forward stack emplacement results."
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
  std::stack<int, std::vector<int>> s;
  int n = 20;
  s.push(n);
  s.emplace(21) += 1;
  const auto &cs = s;
  n = cs.top();
  s.pop();
  return n + cs.top();
}
