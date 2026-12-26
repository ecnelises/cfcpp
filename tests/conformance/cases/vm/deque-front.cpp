/* cf-test
purpose = "Trap front on an empty deque."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <deque>
int main() {
  std::deque<int> d;
  return d.front(); // cf-fail
}
