/* cf-test
purpose = "A barrier includes an in-flight callback even after its task has left the ready queue."
clauses = ["saferecl.rcu.general", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
#include <thread>
int main() {
  int n = 0;
  std::atomic<int> step(0);
  std::thread worker([&] {
    std::rcu_retire(&n, [&](int *p) {
      step.store(1);
      step.notify_one();
      step.wait(1);
      *p = 42;
    });
  });
  step.wait(0);
  std::rcu_synchronize();
  std::thread release([&] {
    step.store(2);
    step.notify_one();
  });
  std::rcu_barrier();
  int result = n;
  worker.join();
  release.join();
  return result;
}
