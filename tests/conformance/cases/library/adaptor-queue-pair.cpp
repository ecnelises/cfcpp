/* cf-test
purpose = "Deduce a queue from two iterators."
clauses = ["queue.cons"]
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
  std::queue q(a, a + 2);
  return q.front() + q.back();
}
