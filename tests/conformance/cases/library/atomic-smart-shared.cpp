/* cf-test
purpose = "Acquire and release strong references during compare-exchange and exchange."
clauses = ["util.smartptr.atomic.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  using P = std::shared_ptr<int>;
  auto x = std::make_shared<int>(1);
  std::atomic<P> a(x);
  if (x.use_count() != 2)
    return 1;
  if (!a.compare_exchange_strong(x, std::make_shared<int>(42)))
    return 2;
  auto p = a.exchange(nullptr);
  if (a.load() || x.use_count() != 1 || p.use_count() != 1)
    return 3;
  return *p;
}
