/* cf-test
purpose = "Read the oldest and newest elements of a queue."
clauses = ["queue.defn"]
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
  std::queue<int> q;
  q.push(20);
  q.emplace(22);
  return q.front() + q.back();
}
