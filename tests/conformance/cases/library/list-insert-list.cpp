/* cf-test
purpose = "Return the first element inserted from a braced list."
clauses = ["list.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{3, 22};
  auto it = l.begin();
  ++it;
  auto r = l.insert(it, {20, 1});
  return *r + *it;
}
