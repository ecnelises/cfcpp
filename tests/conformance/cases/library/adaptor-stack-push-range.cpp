/* cf-test
purpose = "Push each range element onto a stack."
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
int main() {
  std::stack<int> s;
  int a[] = {20, 22};
  s.push_range(a);
  int n = s.top();
  s.pop();
  return n + s.top();
}
