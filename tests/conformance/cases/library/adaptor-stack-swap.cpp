/* cf-test
purpose = "Preserve references to swapped stack elements."
clauses = ["stack.special"]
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
  std::stack<int> q(std::deque<int>{20});
  std::stack<int> p(std::deque<int>{22});
  int &ref = q.top();
  swap(q, p);
  return &ref == &p.top() ? ref + q.top() : 1;
}
