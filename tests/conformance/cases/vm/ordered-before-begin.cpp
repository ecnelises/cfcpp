/* cf-test
purpose = "Trap decrement of a nonempty set begin iterator."
clauses = ["iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::set<int> s{1};
  auto it = s.begin();
  --it; // cf-fail
}
