/* cf-test
purpose = "Deduce the forward list element type from an iterator pair."
clauses = ["forward.list.cons"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.cons"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {20, 22};
  std::forward_list l(a, a + 2);
  static_assert(std::is_same_v<decltype(l), std::forward_list<int>>);
  return l.front() + *std::next(l.begin());
}
