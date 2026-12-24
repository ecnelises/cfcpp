/* cf-test
purpose = "Make a protection slot visible to an object retired in another translation unit."
clauses = ["saferecl.hp.holder.mem", "saferecl.hp.base", "dcl.inline"]
mode = "run"
result = 42
years = [26]
hosted = true
units = ["units/hazard-slot.cc"]
*/
#include <hazard_pointer>
struct Node : std::hazard_pointer_obj_base<Node> {
  int n = 42;
};
void retire(Node *);
int main() {
  auto p = new Node;
  auto h = std::make_hazard_pointer();
  h.reset_protection(p);
  retire(p);
  return p->n;
}
