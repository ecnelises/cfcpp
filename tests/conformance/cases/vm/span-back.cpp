/* cf-test
purpose = "An empty span does not have a last element."
clauses = ["span.elem"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <span>
int main() {
  std::span<int> s;
  return s.back(); // cf-fail
}
