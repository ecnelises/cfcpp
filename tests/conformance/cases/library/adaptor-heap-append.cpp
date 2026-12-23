/* cf-test
purpose = "Combine a source sequence with a populated container."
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
  int a[] = {10, 42, 22};
  std::vector<int> v{20, 30};
  std::priority_queue q(a, a + 3, std::less<int>{}, v);
  return q.size() == 5 ? q.top() : 0;
}
