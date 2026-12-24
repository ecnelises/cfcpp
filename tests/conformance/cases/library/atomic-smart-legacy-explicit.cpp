/* cf-test
purpose = "Copy the observed pointer back after a failed legacy comparison."
clauses = ["depr.util.smartptr.shared.atomic"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <memory>
int main() {
  using P = std::shared_ptr<int>;
  P p, expected;
  std::atomic_store_explicit(&p, std::make_shared<int>(42),
                             std::memory_order_release);
  if (std::atomic_compare_exchange_weak_explicit(&p, &expected, P{},
                                                 std::memory_order_acq_rel,
                                                 std::memory_order_acquire))
    return 1;
  auto r = std::atomic_exchange_explicit(&p, P{}, std::memory_order_relaxed);
  if (r != expected || std::atomic_load_explicit(&p, std::memory_order_acquire))
    return 2;
  if (std::atomic_is_lock_free(&p))
    return 3;
  return *expected;
}
