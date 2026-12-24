/* cf-test
purpose = "Retain both objects when a second holder changes its association before swapping."
clauses = ["saferecl.hp.general", "saferecl.hp.base", "saferecl.hp.holder.ctor", "saferecl.hp.holder.mem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
int n;
struct Node : std::hazard_pointer_obj_base<Node> {
  int value;
  Node(int x) : value(x) {}
  ~Node() { n += value; }
};
int main() {
  auto a = std::make_hazard_pointer();
  auto b = std::make_hazard_pointer();
  auto p = new Node(12);
  auto q = new Node(30);
  a.reset_protection(p);
  b.reset_protection(p);
  p->retire();
  b.reset_protection(q);
  q->retire();
  if (n || p->value != 12 || q->value != 30)
    return 1;
  a.swap(b);
  b = std::move(b);
  if (n || b.empty())
    return 2;
  auto c = std::move(b);
  if (!b.empty() || c.empty())
    return 3;
  int result = p->value + q->value;
  c = std::move(a);
  if (!a.empty() || c.empty() || q->value != 30)
    return 4;
  return result;
}
