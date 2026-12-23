/* cf-test
purpose = "Restore the heap after appending a range."
clauses = ["priqueue.members"]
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
  int a[] = {20, 42, 3};
  std::priority_queue<int> q;
  q.push(1);
  q.push_range(a);
  return q.size() == 4 ? q.top() : 0;
}
