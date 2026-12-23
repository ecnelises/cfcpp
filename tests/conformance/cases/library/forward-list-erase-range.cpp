/* cf-test
purpose = "Preserve the excluded endpoint of an open erase range."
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
  std::forward_list<int> l{1, 2, 3, 42};
  auto p = std::next(l.begin(), 3);
  auto i = l.erase_after(l.cbefore_begin(), p);
  return i == p && i == l.begin() ? *i : 1;
}
