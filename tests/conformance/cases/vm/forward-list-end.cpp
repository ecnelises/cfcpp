/* cf-test
purpose = "Trap dereference of the past-the-end iterator."
clauses = ["forward.list.iter","iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
[cxx20]
clauses = ["forwardlist.iter","iterator.requirements.general"]
*/
#include <forward_list>
int main() {
  std::forward_list<int> l{42};
  return *l.end(); // cf-fail
}
