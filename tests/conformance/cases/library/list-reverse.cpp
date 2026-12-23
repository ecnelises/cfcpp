/* cf-test
purpose = "Reverse links without moving element objects."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 22};
  auto p = l.begin();
  int *q = &*p;
  l.reverse();
  return l.front() == 22 && p == std::next(l.begin()) && q == &*p
             ? l.front() + *q
             : 1;
}
