/* cf-test
purpose = "Keep an object alive after resetting the original owner."
clauses = ["expr.const", "util.smartptr.shared.create", "util.smartptr.weak.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  auto p = std::make_shared<int>(42);
  std::weak_ptr w(p);
  auto q = w.lock();
  p.reset();
  if (w.expired() || q.use_count() != 1)
    return 1;
  return *q;
}
static_assert(f() == 42);
int main() { return f(); }
