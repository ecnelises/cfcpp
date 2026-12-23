/* cf-test
purpose = "Heapify after fallback insertion into a custom sequence."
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
struct C : std::vector<int> {
  void append_range(int (&)[3]) = delete;
};
int main() {
  std::priority_queue<int, C> q;
  q.emplace(20);
  int a[] = {10, 42, 15};
  q.push_range(a);
  return q.size() == 4 ? q.top() : 1;
}
