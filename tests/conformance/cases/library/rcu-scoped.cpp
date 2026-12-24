/* cf-test
purpose = "Use a domain as a scoped lock and synchronize with an earlier reader."
clauses = ["saferecl.rcu.domain.general", "saferecl.rcu.domain.members", "saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mutex>
#include <rcu>
#include <thread>
int main() {
  auto &d = std::rcu_default_domain();
  int n = 0;
  std::atomic<bool> start = false;
  std::thread t([&] {
    std::scoped_lock lock(d);
    n = 42;
    start = true;
    start.notify_all();
  });
  start.wait(false);
  std::rcu_synchronize(d);
  t.join();
  return n;
}
