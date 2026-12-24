/* cf-test
purpose = "Transfer unique ownership then cast an alias back through const void."
clauses = ["expr.const", "util.smartptr.shared.const", "util.smartptr.shared.cast"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  auto x = std::make_unique<int>(42);
  std::shared_ptr p(std::move(x));
  std::shared_ptr<const void> q = p;
  auto r = std::const_pointer_cast<int>(
      std::static_pointer_cast<const int>(std::move(q)));
  if (x || q || p.use_count() != 2)
    return 1;
  return *r;
}
static_assert(f() == 42);
int main() { return f(); }
