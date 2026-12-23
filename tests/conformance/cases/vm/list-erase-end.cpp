/* cf-test
purpose = "Require a dereferenceable element to erase."
clauses = ["list.overview","iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42};
  l.erase(l.end()); // cf-fail
}
