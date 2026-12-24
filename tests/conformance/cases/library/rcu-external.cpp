/* cf-test
purpose = "Move a unique resource into a deferred non-intrusive callback."
clauses = ["saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
#include <rcu>
int main() {
  auto &d = std::rcu_default_domain();
  int result = 0;
  auto resource = std::make_unique<int>(42);
  d.lock();
  std::rcu_retire(&result, [p = std::move(resource)](int *x) { *x = *p; });
  if (resource || result)
    return 1;
  d.unlock();
  std::rcu_barrier();
  return result;
}
