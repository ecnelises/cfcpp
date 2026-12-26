/* cf-test
purpose = "Reject front on an empty chain."
clauses = ["list.overview"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <list>
int main() {
  std::list<int> l;
  return l.front(); // cf-fail
}
