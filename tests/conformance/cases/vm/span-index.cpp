/* cf-test
purpose = "An index equal to size is outside the view."
clauses = ["span.elem"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <span>
int main() {
  int a[2]{};
  std::span s(a);
  return s[2]; // cf-fail
}
