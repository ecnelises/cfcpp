/* cf-test
purpose = "Return the last element inserted from an iterator pair."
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
  std::forward_list<int> l{21};
  int a[] = {9, 21};
  auto p = l.insert_after(l.before_begin(), a, a + 2);
  return *p + *std::next(p);
}
