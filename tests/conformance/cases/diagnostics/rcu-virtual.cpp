/* cf-test
purpose = "Reject retirement through a virtual RCU base."
clauses = ["saferecl.rcu.general", "saferecl.rcu.base"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <rcu>
struct Node : virtual std::rcu_obj_base<Node> {};
void f(Node *p) {
  p->retire(); // cf-fail
}
