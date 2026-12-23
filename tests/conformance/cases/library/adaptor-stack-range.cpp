/* cf-test
purpose = "Initialize a stack from a tagged range in traversal order."
clauses = ["stack.cons"]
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
  std::stack s(std::from_range, a);
  int x = s.top();
  s.pop();
  return x + s.top();
}
