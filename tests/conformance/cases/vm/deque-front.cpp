/* cf-test
purpose = "Trap front on an empty deque."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <deque>
int main() {
  std::deque<int> d;
  return d.front(); // cf-fail
}
