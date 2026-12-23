/* cf-test
purpose = "Construct a stack with an allocator."
clauses = ["stack.cons.alloc"]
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
  std::stack<int> s(a);
  s.push(42);
  return s.top();
}
