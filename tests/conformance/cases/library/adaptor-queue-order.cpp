/* cf-test
purpose = "Compare queues lexicographically in both directions."
clauses = ["queue.ops"]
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
  std::queue<int> q(std::deque<int>{2, 10});
  std::queue<int> r(std::deque<int>{2, 11});
  return q < r && q <= r && r > q && r >= q && q == q && q != r ? 42 : 1;
}
