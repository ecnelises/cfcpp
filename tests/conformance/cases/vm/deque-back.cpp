/* cf-test
purpose = "Trap back on an empty deque."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <deque>
int main() {
  std::deque<int> d;
  return d.back(); // cf-fail
}
