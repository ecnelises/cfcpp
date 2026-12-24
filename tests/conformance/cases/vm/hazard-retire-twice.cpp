/* cf-test
purpose = "Reject a second retirement while a hazard pointer keeps the object alive."
clauses = ["saferecl.hp.base"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <hazard_pointer>
struct Node : std::hazard_pointer_obj_base<Node> {};
int main() {
  auto p = new Node;
  auto holder = std::make_hazard_pointer();
  holder.reset_protection(p);
  p->retire();
  p->retire(); // cf-fail
  return 1;
}
