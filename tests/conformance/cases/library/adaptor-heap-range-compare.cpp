/* cf-test
purpose = "Deduce a minimum heap from a tagged range."
clauses = ["priqueue.cons"]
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
  int a[] = {77, 42, 55};
  std::priority_queue q(std::from_range, a, std::greater<int>{});
  return q.top();
}
