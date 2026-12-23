/* cf-test
purpose = "Return the last inserted braced-list element."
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
  std::forward_list<int> l{1};
  auto p = l.insert_after(l.begin(), {20, 22});
  return *p + *std::next(l.begin());
}
