/* cf-test
purpose = "Wire up enable_shared_from_this during constant evaluation."
clauses = ["expr.const", "util.smartptr.enab", "util.smartptr.weak.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
struct Object : std::enable_shared_from_this<Object> {
  int value;
  constexpr explicit Object(int n) : value(n) {}
};
constexpr int f() {
  auto p = std::make_shared<Object>(42);
  auto q = p->shared_from_this();
  auto w = q->weak_from_this();
  p.reset();
  if (w.expired() || !w.owner_equal(q))
    return 1;
  return w.lock()->value;
}
static_assert(f() == 42);
int main() { return f(); }
