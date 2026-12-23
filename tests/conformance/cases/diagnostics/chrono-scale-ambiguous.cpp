/* cf-test
purpose = "Diagnose equal length routes through the system clock and UTC."
clauses = ["time.clock.cast.fn"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <chrono>
using namespace std::chrono;
struct A {
  static sys_seconds to_sys(const time_point<A, minutes> &t) {
    return sys_seconds(t.time_since_epoch());
  }
  static utc_seconds to_utc(const time_point<A, minutes> &t) {
    return utc_clock::from_sys(to_sys(t));
  }
};
struct B {
  static time_point<B, seconds> from_sys(sys_seconds t) {
    return time_point<B, seconds>(t.time_since_epoch());
  }
  static time_point<B, seconds> from_utc(utc_seconds t) {
    return from_sys(utc_clock::to_sys(t));
  }
};
int main() {
  auto q = clock_cast<B>(time_point<A, minutes>(minutes(5))); // cf-fail

  return 0;
}
