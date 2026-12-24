/* cf-test
purpose = "Reject a non-protectable object in a typed protection request."
clauses = ["saferecl.hp.general", "saferecl.hp.holder.mem"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <hazard_pointer>
struct Node : std::hazard_pointer_obj_base<Node>,
              std::hazard_pointer_obj_base<int> {};
int main() {
  auto holder = std::make_hazard_pointer();
  Node *p = nullptr;
  holder.reset_protection(p); // cf-fail
}
