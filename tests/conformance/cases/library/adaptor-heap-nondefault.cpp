/* cf-test
purpose = "Allow explicit construction with a nondefault comparator."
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
struct F {
  bool rev;
  explicit F(bool b) : rev(b) {}
  bool operator()(int a, int b) const { return rev ? a > b : a < b; }
};
int main() {
  using Q = std::priority_queue<int, std::vector<int>, F>;
  static_assert(!std::is_default_constructible_v<Q>);
  Q q(F(true));
  q.push(42);
  q.push(95);
  return q.top();
}
