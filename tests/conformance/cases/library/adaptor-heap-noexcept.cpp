/* cf-test
purpose = "Account for a throwing comparator swap."
clauses = ["priqueue.special","priqueue.overview"]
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
struct C {
  bool operator()(int a, int b) const { return a < b; }
  friend void swap(C &, C &) noexcept(false) {}
};
using Q = std::priority_queue<int, std::vector<int>, C>;
static_assert(!noexcept(std::declval<Q &>().swap(std::declval<Q &>())));
int main() { return 42; }
