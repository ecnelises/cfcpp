/* cf-test
purpose = "Do not erase using a position in another chain."
clauses = ["list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42}, r{2};
  l.erase(r.begin()); // cf-fail
}
