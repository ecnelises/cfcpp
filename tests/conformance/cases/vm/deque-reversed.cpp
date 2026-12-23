/* cf-test
purpose = "Require a valid forward subrange in range erasure."
clauses = ["sequence.reqmts","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <deque>
int main() {
  std::deque<int> d{42};
  d.erase(d.end(), d.begin()); // cf-fail
}
