/* cf-test
purpose = "Delegate to a valid container append_range member."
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
struct C : std::deque<int> {
  static inline int calls;
  void append_range(int (&a)[2]) {
    ++calls;
    push_back(a[0]);
    push_back(a[1]);
  }
};
int main() {
  int a[] = {20, 22};
  std::queue<int, C> q;
  q.push_range(a);
  return C::calls == 1 && q.size() == 2 ? q.front() + q.back() : 1;
}
