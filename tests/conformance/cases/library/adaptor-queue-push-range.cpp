/* cf-test
purpose = "Append a range to a queue."
clauses = ["queue.mod"]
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
  std::queue<int> q;
  q.push_range(a);
  return q.front() + q.back();
}
