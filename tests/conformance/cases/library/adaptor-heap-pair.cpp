/* cf-test
purpose = "Heapify an iterator pair in the default container."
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
  int a[] = {20, 42, 22};
  std::priority_queue<int> q(a, a + 3);
  return q.top();
}
