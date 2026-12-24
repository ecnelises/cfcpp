/* cf-test
purpose = "Exchange strong owners and observe weak expiry inside a constant expression."
clauses = ["expr.const", "util.smartptr.atomic.shared", "util.smartptr.atomic.weak"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  auto p = std::make_shared<int>(41);
  std::atomic<std::shared_ptr<int>> a(p);
  std::atomic<std::weak_ptr<int>> w;
  w.store(p);
  if (!a.compare_exchange_strong(p, std::make_shared<int>(42)))
    return 1;
  p.reset();
  if (!w.load().expired())
    return 2;
  return *a.load();
}
static_assert(f() == 42);
int main() { return f(); }
