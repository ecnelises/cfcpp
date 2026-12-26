/* cf-test
purpose = "Require a nonempty string for back()."
clauses = ["string.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <string>
int main() {
  std::string s;
  return s.back(); // cf-fail
}
