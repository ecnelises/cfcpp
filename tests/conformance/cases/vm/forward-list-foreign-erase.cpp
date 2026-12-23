/* cf-test
purpose = "Do not erase using a position in another chain."
clauses = ["forward.list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.modifiers"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42}, r{2};
  l.erase_after(r.before_begin()); // cf-fail
}
