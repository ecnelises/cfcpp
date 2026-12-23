/* cf-test
purpose = "Require a system time point as the result of a user-defined to_sys function."
clauses = ["time.clock.cast.sys", "time.clock.cast.fn"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <chrono>
using namespace std::chrono;
struct Invalid {
  static utc_seconds to_sys(time_point<Invalid, seconds> t) {
    return utc_seconds(t.time_since_epoch());
  }
};
int main() {
  auto d = clock_cast<system_clock>(time_point<Invalid, seconds>{}); // cf-fail
  return 0;
}
