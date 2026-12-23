/* cf-test
purpose = "Reject removal from an empty chain."
clauses = ["list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l;
  l.pop_back(); // cf-fail
}
