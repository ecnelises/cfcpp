/* cf-test
purpose = "Reject repeated retirement before a grace period completes."
clauses = ["saferecl.rcu.base"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <rcu>
struct Node : std::rcu_obj_base<Node> {};
int main() {
  std::rcu_default_domain().lock();
  auto p = new Node;
  p->retire();
  p->retire(); // cf-fail
  return 1;
}
