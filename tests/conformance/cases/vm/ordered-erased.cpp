/* cf-test
purpose = "Trap use of an iterator after its node has been erased."
clauses = ["iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <set>
int main() {
  std::set<int> s{1};
  auto it = s.begin();
  s.erase(1);
  return *it; // cf-fail
}
