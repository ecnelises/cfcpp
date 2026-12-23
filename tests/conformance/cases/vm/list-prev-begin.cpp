/* cf-test
purpose = "Trap decrement of the first iterator."
clauses = ["list.overview","iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <list>
int main() {
  std::list<int> l{42};
  auto p = l.begin();
  --p; // cf-fail
  return p == l.end() ? 1 : 2;
}
