/* cf-test
purpose = "Return the predecessor when inserting zero elements."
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
  std::forward_list<int> l{42};
  auto p = l.before_begin();
  return l.insert_after(p, 0, 5) == p ? l.front() : 1;
}
