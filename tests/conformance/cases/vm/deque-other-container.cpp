/* cf-test
purpose = "Reject erasure using a position belonging to a different container."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <deque>
int main() {
  std::deque<int> a{42}, b{7};
  a.erase(b.begin()); // cf-fail
}
