/* cf-test
purpose = "Preserve an older reader when the newest reader closes first."
clauses = ["saferecl.rcu.general", "saferecl.rcu.domain.members", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
#include <thread>
int main() {
  auto &d = std::rcu_default_domain();
  int n = 0;
  d.lock();
  std::thread t([&] {
    d.lock();
    std::rcu_retire(&n, [](int *p) { *p = 42; });
    d.unlock();
  });
  t.join();
  if (n)
    return 1;
  d.unlock();
  std::rcu_barrier();
  return n;
}
