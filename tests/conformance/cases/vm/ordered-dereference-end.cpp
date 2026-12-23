/* cf-test
purpose = "Trap dereferencing the past-the-end set iterator."
clauses = ["iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::set<int> s;
  return *s.end(); // cf-fail
}
