/* cf-test
purpose = "Use greater to pop the smallest elements first."
clauses = ["priqueue.members"]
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
  std::priority_queue<int, std::vector<int>, std::greater<int>> q;
  q.emplace(50);
  q.emplace(20);
  q.emplace(22);
  int x = q.top();
  q.pop();
  return x + q.top();
}
