/* cf-test
purpose = "Trap dereference of the past-the-end iterator."
clauses = ["list.overview","iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42};
  return *l.end(); // cf-fail
}
