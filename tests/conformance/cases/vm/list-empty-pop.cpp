/* cf-test
purpose = "Reject removal from an empty chain."
clauses = ["list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <list>
int main() {
  std::list<int> l;
  l.pop_back(); // cf-fail
}
