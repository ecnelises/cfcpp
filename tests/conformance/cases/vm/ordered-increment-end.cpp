/* cf-test
purpose = "Trap increment past the end of a tree."
clauses = ["iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::set<int> s{1};
  auto it = s.end();
  ++it; // cf-fail
}
