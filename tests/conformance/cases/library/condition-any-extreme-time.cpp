/* cf-test
purpose = "Check distant absolute deadlines and overflowing tick differences without sleeping."
clauses = ["thread.condvarany.wait", "thread.req.timing"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
using namespace std::chrono;
struct Lock {
  std::condition_variable_any &cv;
  bool held = true;
  void unlock() {
    held = false;
    cv.notify_one();
  }
  void lock() { held = true; }
};
struct Clock {
  using duration = nanoseconds;
  using rep = duration::rep;
  using period = duration::period;
  using time_point = std::chrono::time_point<Clock>;
  static constexpr bool is_steady = true;
  static time_point now() noexcept { return time_point(nanoseconds(-2)); }
};
int main() {
  std::condition_variable_any cv;
  Lock lock{cv};
  using Far = time_point<steady_clock, seconds>;
  using Before = time_point<Clock, nanoseconds>;
  if (cv.wait_until(lock, Far::max()) != std::cv_status::no_timeout) return 1;
  if (cv.wait_until(lock, Far::min()) != std::cv_status::timeout) return 2;
  if (cv.wait_until(lock, Before::max()) != std::cv_status::no_timeout) return 3;
  if (cv.wait_until(lock, Before(nanoseconds(-3))) != std::cv_status::timeout) return 4;
  if (cv.wait_until(lock, Before(nanoseconds(-1))) != std::cv_status::no_timeout) return 5;
  using Thirds = duration<long long, std::ratio<1, 3>>;
  if (cv.wait_for(lock, Thirds(12000000000LL)) != std::cv_status::no_timeout) return 6;
  return lock.held ? 42 : 7;
}
