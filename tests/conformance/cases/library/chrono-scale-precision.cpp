/* cf-test
purpose = "Preserve input ticks across identity conversions and widen coarse periods to seconds."
clauses = ["time.clock.cast.id", "time.clock.cast.sys.utc", "time.clock.gps.members", "time.clock.tai.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

using D = duration<int, std::ratio<2, 3>>;
using T = std::common_type_t<D, seconds>;
int main() {
  auto s = sys_time<D>(D(3));
  auto utc = clock_cast<utc_clock>(s);
  static_assert(std::is_same_v<decltype(utc), utc_time<T>>);
  static_assert(
      std::is_same_v<decltype(clock_cast<system_clock>(s)), sys_time<D>>);
  auto f = clock_time_conversion<utc_clock, utc_clock>{};
  static_assert(std::is_same_v<decltype(f(utc)), utc_time<T>>);
  static_assert(
      std::is_same_v<decltype(clock_cast<tai_clock>(sys_days{})), tai_seconds>);
  static_assert(
      std::is_same_v<decltype(clock_cast<gps_clock>(sys_time<nanoseconds>{})),
                     gps_time<nanoseconds>>);
  return utc.time_since_epoch() == seconds(2) &&
                 clock_cast<system_clock>(utc) == s
             ? 42
             : 1;
}
