/* cf-test
purpose = "Copy an lvalue after a forward iterator."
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
  int a = 1, b = 20, c = 22;
  l.push_front(a);
  l.push_front(b);
  l.insert_after(l.begin(), c);
  return l.front() + *std::next(l.begin());
}
