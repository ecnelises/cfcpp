/* cf-test
purpose = "Retain the identity of an expired owner throughout weak compare-exchange."
clauses = ["util.smartptr.atomic.weak"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  using W = std::weak_ptr<int>;
  auto p = std::make_shared<int>(1);
  auto q = std::make_shared<int>(2);
  W expected(q);
  std::atomic<W> watch(p);
  p.reset();
  q.reset();
  if (watch.compare_exchange_strong(expected, W{}))
    return 1;
  if (!watch.compare_exchange_strong(expected, W{}, std::memory_order_release))
    return 2;
  if (watch.compare_exchange_strong(expected, W{}))
    return 3;
  return expected.expired() ? 42 : 4;
}
