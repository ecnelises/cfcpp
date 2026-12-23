/* cf-test
purpose = "Return the successor of an erased element."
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
  std::list<int> l{10, 20, 22};
  auto r = l.erase(l.begin());
  return *r + l.back();
}
