/* cf-test
purpose = "Combine front emplacement with removal."
clauses = ["forward.list.modifiers"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.modifiers"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l;
  l.push_front(22);
  l.emplace_front(20);
  int a = l.front();
  l.pop_front();
  return a + l.front();
}
