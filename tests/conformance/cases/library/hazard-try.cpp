/* cf-test
purpose = "On comparison failure, update the caller pointer without keeping the failed association."
clauses = ["saferecl.hp.holder.mem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
struct Node : std::hazard_pointer_obj_base<Node> {
  int v = 42;
};
int main() {
  Node a, b;
  std::atomic<Node *> source(&a);
  auto h = std::make_hazard_pointer();
  Node *q = &b;
  if (h.try_protect(q, source) || q != &a)
    return 1;
  if (!h.try_protect(q, source))
    return 2;
  source.store(nullptr);
  if (h.try_protect(q, source) || q)
    return 3;
  if (!h.try_protect(q, source) || h.protect(source))
    return 4;
  h.reset_protection(static_cast<Node *>(nullptr));
  return h.empty() ? 5 : 42;
}
