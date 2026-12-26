/* cf-test
purpose = "Reject removal from an empty chain."
clauses = ["forward.list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
[cxx20]
clauses = ["forwardlist.modifiers"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l;
  l.pop_front(); // cf-fail
}
