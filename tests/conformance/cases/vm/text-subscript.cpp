/* cf-test
purpose = "Reject a subscript beyond the string terminator."
clauses = ["string.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <string>
int main() {
  std::string s = "a";
  return s[2]; // cf-fail
}
