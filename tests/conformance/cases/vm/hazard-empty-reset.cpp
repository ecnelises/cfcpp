/* cf-test
purpose = "Reject a reset on an empty holder."
clauses = ["saferecl.hp.holder.mem"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <hazard_pointer>
int main() {
  std::hazard_pointer holder;
  holder.reset_protection(); // cf-fail
  return 1;
}
