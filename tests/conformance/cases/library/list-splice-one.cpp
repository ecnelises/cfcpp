/* cf-test
purpose = "Preserve the iterator to a single node transferred between lists."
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
  std::list<int> a{20}, b{22, 2};
  auto p = b.begin();
  a.splice(a.end(), b, p);
  return p == std::next(a.begin()) && a.size() == 2 && b.size() == 1
             ? a.front() + *p
             : 0;
}
