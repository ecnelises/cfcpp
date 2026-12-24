/* cf-test
purpose = "Deduce a shared pointer from a weak observer of externally allocated storage."
clauses = ["expr.const", "util.smartptr.shared.const", "util.smartptr.weak.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  std::shared_ptr<int> p(new int(42));
  std::weak_ptr<int> w(p);
  std::shared_ptr q(w);
  p.reset();
  return *q;
}
static_assert(f() == 42);
int main() { return f(); }
