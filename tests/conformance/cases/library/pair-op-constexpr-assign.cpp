/* cf-test
purpose = "Copy assignment is available in constant evaluation"
clauses = ["pairs.pair","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
constexpr int f() {
  std::pair<int, int> p(20, 22);
  std::pair<int, int> q(40, 0);
  q = p;
  return q.first + q.second;
}
static_assert(f() == 42);
int main() { return f(); }
