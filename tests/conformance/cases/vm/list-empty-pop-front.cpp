/* cf-test
purpose = "Reject pop_front on an empty list."
clauses = ["list.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <list>
int main() {
  std::list<int> l;
  l.pop_front(); // cf-fail
}
