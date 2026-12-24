/* cf-test
purpose = "Throw bad_weak_ptr on promotion of an expired observer."
clauses = ["expr.const", "util.smartptr.weak.bad", "util.smartptr.shared.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  auto p = std::make_shared<int>(42);
  std::weak_ptr w(p);
  p.reset();
  if (!w.expired() || w.lock())
    return 1;
  try {
    std::shared_ptr q(w);
  } catch (const std::bad_weak_ptr &) {
    return 42;
  }
  return 2;
}
static_assert(f() == 42);
int main() { return f(); }
