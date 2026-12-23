/* cf-test
purpose = "Require a dereferenceable element to erase."
clauses = ["forward.list.iter","iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.iter","iterator.requirements.general"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42};
  l.erase_after(l.begin()); // cf-fail
}
