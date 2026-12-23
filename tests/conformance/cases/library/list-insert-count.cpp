/* cf-test
purpose = "Insert repeated elements at the end of a nonempty list."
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
  std::list<int> l{1, 2};
  auto i = l.insert(l.end(), 2, 21);
  return l.size() == 4 ? *i + l.back() : 1;
}
