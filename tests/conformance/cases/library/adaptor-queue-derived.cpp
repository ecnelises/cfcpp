/* cf-test
purpose = "Expose the protected sequence to derived adaptors."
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
struct Q : std::queue<int> {
  int sum() { return c[0] + c[1]; }
};
int main() {
  Q q;
  q.push(20);
  q.push(22);
  return q.sum();
}
