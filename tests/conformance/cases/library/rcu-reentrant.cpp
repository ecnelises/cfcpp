/* cf-test
purpose = "Invoke a callback outside domain bookkeeping and permit recursive retirement."
clauses = ["saferecl.rcu.general", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
int main() {
  int n = 0;
  auto &d = std::rcu_default_domain();
  d.lock();
  std::rcu_retire(&n, [](int *v) {
    auto &d = std::rcu_default_domain();
    d.lock();
    *v = 18;
    std::rcu_retire(v, [](int *i) { *i += 24; });
    d.unlock();
  });
  d.unlock();
  std::rcu_barrier();
  std::rcu_barrier();
  return n;
}
