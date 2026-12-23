/* cf-test
purpose = "Preserve references from emplacement across unrelated erasure."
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
  std::list<int> l;
  int &x = l.emplace_front(20);
  int &y = l.emplace_back(21);
  ++y;
  auto p = l.emplace(l.cbegin(), 7);
  l.erase(p);
  return &x == &l.front() && &y == &l.back() ? x + y : 0;
}
