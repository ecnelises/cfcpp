/* cf-test
purpose = "Trap decrement of an empty map end iterator."
clauses = ["iterator.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <map>
int main() {
  std::map<int, int> m;
  auto it = m.begin();
  --it; // cf-fail
}
