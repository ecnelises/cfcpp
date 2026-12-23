/* cf-test
purpose = "Deduce queue element type from a deque."
clauses = ["queue.cons"]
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
  std::queue q(d);
  return q.front() + q.back();
}
