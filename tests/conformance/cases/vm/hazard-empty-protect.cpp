/* cf-test
purpose = "Require an owned slot even when the source is null."
clauses = ["saferecl.hp.holder.mem"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <hazard_pointer>
struct Node : std::hazard_pointer_obj_base<Node> {};
int main() {
  std::hazard_pointer holder;
  std::atomic<Node *> src(nullptr);
  holder.protect(src); // cf-fail
  return 1;
}
