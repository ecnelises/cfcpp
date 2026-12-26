/* cf-test
purpose = "Dereferencing a failed expected violates the observer precondition."
clauses = ["expected.object.obs"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <expected>
int main() {
  std::expected<int, int> x(std::unexpect, 1);
  return *x; // cf-fail
}
