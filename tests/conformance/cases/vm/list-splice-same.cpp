/* cf-test
purpose = "Reject splicing an entire chain into itself."
clauses = ["list.ops"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42};
  l.splice(l.end(), l); // cf-fail
}
