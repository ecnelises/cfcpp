/* cf-test
purpose = "Prefer the user-defined direct route over both indirect routes."
clauses = ["time.clock.cast.fn", "time.clock.conv"]
mode = "run"
result = 42
hosted = true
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
template <> struct std::chrono::clock_time_conversion<B, A> {
  time_point<B, seconds> operator()(const time_point<A, minutes> &t) const {
    return time_point<B, seconds>(seconds(42));
  }
};
int main() {
  auto q = clock_cast<B>(time_point<A, minutes>(minutes(5)));
  return q.time_since_epoch() == seconds(42) ? 42 : 0;
}
