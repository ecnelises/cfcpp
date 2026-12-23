/* cf-test
purpose = "Return the last of multiple inserted copies."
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
  std::forward_list<int> l{20};
  auto p = l.insert_after(l.cbefore_begin(), 3, 22);
  return *p + *std::next(p);
}
