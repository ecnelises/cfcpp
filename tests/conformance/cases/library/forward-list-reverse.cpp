/* cf-test
purpose = "Reverse links without moving element objects."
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
  std::forward_list<int> l{20, 22};
  auto p = l.begin();
  int *q = &*p;
  l.reverse();
  return l.front() == 22 && p == std::next(l.begin()) && q == &*p
             ? l.front() + *q
             : 1;
}
