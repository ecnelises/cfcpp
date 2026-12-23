/* cf-test
purpose = "Transfer a sorted sequence and its iterators into the destination."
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
  std::list<int> a{20, 30}, b{22, 40};
  auto p = b.begin();
  int *q = &*p;
  a.merge(b);
  return b.empty() && q == &*std::next(a.begin()) && p == std::next(a.begin())
             ? a.front() + *p
             : 1;
}
