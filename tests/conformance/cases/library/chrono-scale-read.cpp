/* cf-test
purpose = "Read the three clocks and check the exception specifications of the fixed offsets."
clauses = ["time.clock.req", "time.clock.utc.members", "time.clock.tai.members", "time.clock.gps.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  static_assert(is_clock_v<utc_clock> && is_clock_v<tai_clock> &&
                is_clock_v<gps_clock>);
  static_assert(
      noexcept(gps_clock::to_utc(std::declval<const gps_seconds &>())));
  static_assert(
      noexcept(tai_clock::from_utc(std::declval<const utc_seconds &>())));
  auto a = system_clock::now();
  auto b = tai_clock::now();
  auto c = gps_clock::now();
  auto d = utc_clock::now();
  return (a.time_since_epoch().count() > 0 &&
          b.time_since_epoch().count() > 0 &&
          c.time_since_epoch().count() > 0 && d.time_since_epoch().count() > 0)
             ? 42
             : 1;
}
