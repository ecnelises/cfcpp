/* cf-test
purpose = "Accessing an error on a successful result violates the observer precondition."
clauses = ["expected.object.obs"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <expected>
int main() {
  std::expected<int, int> x(1);
  return x.error(); // cf-fail
}
