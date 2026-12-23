/* cf-test
purpose = "Return the successor of the erased element."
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
  std::forward_list<int> l{20, 1, 22};
  auto p = l.erase_after(l.begin());
  return l.front() + *p;
}
