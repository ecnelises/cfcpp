/* cf-test
purpose = "Reject back on an empty list."
clauses = ["list.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <list>
int main() {
  std::list<int> l;
  return l.back(); // cf-fail
}
