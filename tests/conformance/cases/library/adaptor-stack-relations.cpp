/* cf-test
purpose = "Name the equality and less-than functions for a stack."
clauses = ["stack.ops"]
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
  std::stack<int> a(std::deque<int>{1, 50});
  std::stack<int> b(std::deque<int>{2, 42});
  return a < b && std::operator==(a, a) && std::operator<(a, b) ? b.top() : 1;
}
