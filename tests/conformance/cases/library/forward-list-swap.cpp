/* cf-test
purpose = "Exchange forward nodes without invalidating element iterators."
clauses = ["forward.list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> a{20}, b{22};
  auto p = a.begin();
  std::swap(a, b);
  return p == b.begin() ? *p + a.front() : 1;
}
