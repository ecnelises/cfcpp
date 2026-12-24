/* cf-test
purpose = "Load, store and replace a shared pointer with the legacy free functions."
clauses = ["depr.util.smartptr.shared.atomic"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <memory>
int main() {
  auto p = std::make_shared<int>(42);
  std::shared_ptr<int> q;
  std::atomic_store(&q, p);
  if (!std::atomic_compare_exchange_strong(&q, &p, std::shared_ptr<int>{}))
    return 1;
  if (q || p.use_count() != 1)
    return 2;
  return *std::atomic_load(&p);
}
