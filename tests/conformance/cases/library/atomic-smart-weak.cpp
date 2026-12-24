/* cf-test
purpose = "Load and promote an atomic weak reference before dropping the last owner."
clauses = ["util.smartptr.atomic.weak"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <memory>
int main() {
  auto p = std::make_shared<int>(42);
  std::atomic<std::weak_ptr<int>> a(p);
  std::weak_ptr<int> w = a.load();
  auto q = w.lock();
  p.reset();
  if (q.use_count() != 1)
    return 1;
  while (!a.compare_exchange_weak(w, {})) {
  }
  return *q;
}
