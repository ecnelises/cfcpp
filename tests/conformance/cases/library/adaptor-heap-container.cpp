/* cf-test
purpose = "Use a copied deque as heap storage."
clauses = ["priqueue.cons"]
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
  std::deque<int> d{50, 42, 77};
  std::priority_queue q(std::greater<int>{}, d);
  return q.top();
}
