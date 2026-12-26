/* cf-test
purpose = "The void dereference observer still requires a successful result."
clauses = ["expected.void.obs"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <expected>
int main() {
  std::expected<void, int> x(std::unexpect, 1);
  *x; // cf-fail
  return 1;
}
