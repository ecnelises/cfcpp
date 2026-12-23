/* cf-test
purpose = "Leave a sorted chain unchanged when merging with itself."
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
  l.merge(l);
  return p == l.begin() ? *p + *std::next(p) : 1;
}
