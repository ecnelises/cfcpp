/* cf-test
purpose = "Give a copy of a protected retired node an independent completion record."
clauses = ["saferecl.rcu.base", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
int count;
struct Node : std::rcu_obj_base<Node> {
  int v;
  Node(int n) : v(n) {}
  ~Node() { count += v; }
};
int main() {
  auto &dom = std::rcu_default_domain();
  dom.lock();
  auto p = new Node(21);
  p->retire();
  auto copy = new Node(*p);
  copy->retire();
  dom.unlock();
  std::rcu_barrier();
  return count;
}
