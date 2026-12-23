/* cf-test
purpose = "Trap increment past the end sentinel."
clauses = ["list.overview","iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42};
  auto p = l.end();
  ++p; // cf-fail
  return *p;
}
