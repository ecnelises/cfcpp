/* cf-test
purpose = "Append by insertion when the container has no viable append_range."
clauses = ["stack.mod"]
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
  void append_range(int (&)[2]) = delete;
};
int main() {
  int a[] = {20, 22};
  std::stack<int, C> s;
  s.push_range(a);
  int n = s.top();
  s.pop();
  return n + s.top();
}
