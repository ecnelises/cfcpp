/* cf-test
purpose = "An exception during a timed writer attempt leaves the mutex accessible to readers."
clauses = ["thread.sharedtimedmutex.class", "thread.sharedtimedmutex.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <mutex>
#include <shared_mutex>
#include <thread>
using namespace std::chrono;
struct Clock {
  using duration = seconds;
  using time_point = std::chrono::time_point<Clock>;
  using rep = duration::rep;
  using period = duration::period;
  static constexpr bool is_steady = false;
  static time_point now() { throw 42; }
};
int main() {
  std::shared_timed_mutex m;
  int n = 0;
  std::shared_lock first(m);
  std::thread t([&] {
    try {
      m.try_lock_until(Clock::time_point{});
    } catch (int e) {
      n = e;
    }
    if (!m.try_lock_shared())
      n = 1;
    else
      m.unlock_shared();
  });
  t.join();
  return n;
}
