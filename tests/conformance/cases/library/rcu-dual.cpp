/* cf-test
purpose = "Use both protection mechanisms sequentially for disjoint lifetimes."
clauses = ["saferecl.rcu.base", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
#include <rcu>
struct Node : std::hazard_pointer_obj_base<Node>, std::rcu_obj_base<Node> {
  int n;
  Node(int v) : n(v) {}
};
int main() {
  auto h = std::make_hazard_pointer();
  auto p = new Node(19);
  h.reset_protection(p);
  p->std::hazard_pointer_obj_base<Node>::retire();
  int n = p->n;
  h.reset_protection();
  auto &d = std::rcu_default_domain();
  d.lock();
  auto q = new Node(23);
  q->std::rcu_obj_base<Node>::retire();
  n += q->n;
  d.unlock();
  std::rcu_barrier();
  return n;
}
