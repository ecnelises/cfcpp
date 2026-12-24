/* cf-test
purpose = "A timed shared lock cannot acquire while another thread holds exclusive ownership."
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
  std::unique_lock hold(m);
  int n = 0;
  std::thread t([&] {
    std::shared_lock r(m, std::chrono::microseconds(20));
    if (!r)
      n = 42;
  });
  t.join();
  hold.unlock();
  return n;
}
