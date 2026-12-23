/* cf-test
purpose = "Remove successive maxima after pushing out of order."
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
  std::priority_queue<int> q;
  q.push(22);
  q.push(20);
  q.push(100);
  q.pop();
  int x = q.top();
  q.pop();
  return x + q.top();
}
