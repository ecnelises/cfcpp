/* cf-test
purpose = "Compare subnanosecond absolute times whose reduced common denominator exceeds intmax_t."
clauses = ["thread.condition.condvar", "thread.req.timing"]
hosted = true
mode = "run"
result = 42
*/
#include <chrono>
#include <condition_variable>
using namespace std::chrono;
struct Watch {
  using duration =
      std::chrono::duration<long long, std::ratio<1, 3000000001LL>>;
  using rep = duration::rep;
  using period = duration::period;
  using time_point = std::chrono::time_point<Watch>;
  static constexpr bool is_steady = false;
  static time_point now() noexcept {
    return time_point(duration(5000000003LL));
  }
};
using Tick = duration<long long, std::ratio<1, 4000000001LL>>;
using Date = time_point<Watch, Tick>;
int main() {
  std::mutex m;
  std::unique_lock l(m);
  std::condition_variable cv;
  // The deadline precedes the current time by less than a nanosecond.
  return cv.wait_until(l, Date(Tick(6666666669LL))) ==
                     std::cv_status::timeout &&
                 l.owns_lock()
             ? 42
             : 1;
}
