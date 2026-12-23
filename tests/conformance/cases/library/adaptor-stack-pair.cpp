/* cf-test
purpose = "Build a vector-backed stack from an iterator pair."
clauses = ["stack.cons"]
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
  std::stack<int, std::vector<int>> s(a, a + 2);
  int x = s.top();
  s.pop();
  return x + s.top();
}
