/* cf-test
purpose = "Check an out-of-range index even inside a reserved block."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <deque>
int main() {
  std::deque<int> d{42};
  return d[1]; // cf-fail
}
