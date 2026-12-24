/* cf-test
purpose = "The writer observes changes made before the last shared owner unlocks."
clauses = ["thread.sharedmutex.class", "thread.lock.shared.locking"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <shared_mutex>
#include <thread>
int main() {
  std::shared_mutex m;
  std::shared_lock hold(m);
  int n = 0;
  std::thread t([&] {
    std::unique_lock w(m);
    n += 20;
  });
  n += 22;
  hold.unlock();
  t.join();
  return n;
}
