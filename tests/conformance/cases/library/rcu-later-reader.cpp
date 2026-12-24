/* cf-test
purpose = "Allow a barrier to finish while a reader that began after retirement is still open."
clauses = ["saferecl.rcu.general", "saferecl.rcu.domain.func"]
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
  std::rcu_retire(&n, [](int *p) { *p = 42; });
  std::atomic<int> step(0);
  std::thread t([&] {
    d.lock();
    step.store(1);
    step.notify_one();
    step.wait(1);
    d.unlock();
  });
  step.wait(0);
  d.unlock();
  std::rcu_barrier();
  int result = n;
  step.store(2);
  step.notify_one();
  t.join();
  return result;
}
