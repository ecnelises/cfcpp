/* cf-test
purpose = "Deduce an allocator from the third argument to a pair constructor."
clauses = ["queue.cons.alloc","stack.cons.alloc"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_adaptor_iterator_pair_constructor = 202106}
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
  int a[] = {20, 22};
  std::allocator<int> alloc;
  std::queue q(a, a + 2, alloc);
  std::stack s(a, a + 2, alloc);
  static_assert(std::is_same_v<decltype(s), std::stack<int>>);
  return q.front() + s.top();
}
