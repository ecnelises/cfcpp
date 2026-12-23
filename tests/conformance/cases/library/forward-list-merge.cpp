/* cf-test
purpose = "Transfer a sorted sequence and its iterators into the destination."
clauses = ["forward.list.ops"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> a{20, 30}, b{22, 40};
  auto p = b.begin();
  int *q = &*p;
  a.merge(b);
  return b.empty() && q == &*std::next(a.begin()) && p == std::next(a.begin())
             ? a.front() + *p
             : 1;
}
