/* cf-test
purpose = "Protect a const pointee after a failed comparison updates the input pointer."
clauses = ["saferecl.hp.base", "saferecl.hp.holder.mem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
struct Value : std::hazard_pointer_obj_base<Value> {
  int n = 42;
};
int main() {
  auto p = new Value;
  std::atomic<const Value *> a(p);
  auto h = std::make_hazard_pointer();
  const Value *q = nullptr;
  if (h.try_protect(q, a) || q != p || !h.try_protect(q, a))
    return 1;
  p->retire();
  return q->n;
}
