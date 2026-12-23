/* cf-test
purpose = "Do not pop after erasing the only remaining item."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <deque>
int main() {
  std::deque<int> d{1};
  d.pop_front();
  d.pop_back(); // cf-fail
}
