/* cf-test
purpose = "Do not insert at a position in a different chain."
clauses = ["list.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42}, r{2};
  l.emplace(r.begin(), 4); // cf-fail
}
