/* cf-test
purpose = "Pair nested protection regions before invoking either kind of deleter."
clauses = ["saferecl.rcu.domain.members", "saferecl.rcu.domain.func", "saferecl.rcu.base", "saferecl.rcu.general"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
int n;
struct Node : std::rcu_obj_base<Node> {
  int value;
  Node(int v) : value(v) {}
  ~Node() { n += value; }
};
static_assert(std::is_trivially_copyable_v<std::rcu_obj_base<Node>>);
int main() {
  auto &d = std::rcu_default_domain();
  d.lock();
  if (!d.try_lock())
    return 1;
  auto p = new Node(18);
  p->retire();
  d.unlock();
  std::rcu_retire(new int(24), [](int *p) {
    n += *p;
    delete p;
  });
  if (n || p->value != 18)
    return 2;
  d.unlock();
  std::rcu_barrier();
  return n;
}
