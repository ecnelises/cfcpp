/* cf-test
purpose = "Reject front on an empty chain."
clauses = ["forward.list.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
[cxx20]
clauses = ["forwardlist.access"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l;
  return l.front(); // cf-fail
}
