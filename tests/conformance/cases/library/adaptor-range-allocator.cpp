/* cf-test
purpose = "Pass an allocator to tagged range constructors."
clauses = ["queue.cons.alloc","stack.cons.alloc"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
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
  std::queue q(std::from_range, a, alloc);
  std::stack s(std::from_range, a, alloc);
  return q.front() + s.top();
}
