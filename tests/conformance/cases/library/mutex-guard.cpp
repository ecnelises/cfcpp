/* cf-test
purpose = "A guard observes the preceding critical section after the owner unlocks."
clauses = ["thread.mutex.class", "thread.lock.guard", "thread.lock.unique"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <thread>
int main() {
  std::mutex m;
  int n = 0;
  std::unique_lock hold(m);
  std::thread t([&] {
    std::lock_guard guard(m);
    n += 22;
  });
  n += 20;
  hold.unlock();
  t.join();
  return n;
}
