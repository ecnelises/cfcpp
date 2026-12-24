/* cf-test
purpose = "Concurrent readers can share ownership while a writer times out."
clauses = ["thread.sharedtimedmutex.class", "thread.lock.shared.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <shared_mutex>
#include <thread>
int main() {
  std::shared_timed_mutex m;
  std::shared_lock hold(m);
  int n = 0;
  std::thread t([&] {
    {
      std::shared_lock r(m, std::try_to_lock);
      if (!r)
        return;
      n = 22;
    }
    if (!m.try_lock_for(std::chrono::microseconds(20)))
      n += 20;
    else
      m.unlock();
  });
  t.join();
  hold.unlock();
  return n;
}
