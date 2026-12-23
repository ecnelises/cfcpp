/* cf-test
purpose = "Retain stack type on allocator-extended move deduction."
clauses = ["stack.cons.alloc","over.match.class.deduct"]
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
  std::allocator<int> a;
  std::stack<int> x;
  x.push(42);
  std::stack y(std::move(x), a);
  static_assert(std::is_same_v<decltype(y), std::stack<int>>);
  return y.top();
}
