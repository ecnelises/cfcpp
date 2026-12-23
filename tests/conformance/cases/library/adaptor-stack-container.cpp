/* cf-test
purpose = "Deduce from copied and moved containers."
clauses = ["stack.cons"]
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
  std::deque<int> d{20, 22};
  std::stack x(d);
  std::stack y(std::move(d));
  int n = x.top();
  y.pop();
  return n + y.top();
}
