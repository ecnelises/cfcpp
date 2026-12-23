/* cf-test
purpose = "Use the destination clock's duration and preserve state across a two-call path."
clauses = ["time.clock.cast.sys", "time.clock.cast.fn"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

struct Event {
  static sys_time<milliseconds> to_sys(time_point<Event, seconds> t) {
    return sys_time<milliseconds>(t.time_since_epoch() + milliseconds(9));
  }
};
struct Other {
  static time_point<Other, microseconds> from_sys(sys_time<milliseconds> s) {
    return time_point<Other, microseconds>(s.time_since_epoch() +
                                           microseconds(8));
  }
};
int main() {
  auto m = clock_cast<Other>(time_point<Event, seconds>(seconds(42)));
  static_assert(std::is_same_v<decltype(m), time_point<Other, microseconds>>);
  return m.time_since_epoch() == microseconds(42009008) ? 42 : 1;
}
