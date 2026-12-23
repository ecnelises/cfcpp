/* cf-test
purpose = "Convert between file and atomic clocks with both intermediate clocks."
clauses = ["time.clock.cast.fn", "time.clock.cast.sys.utc", "time.clock.cast.sys", "time.clock.cast.utc"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  auto day = sys_days{year(2000) / 1 / 1};
  if (clock_cast<system_clock>(day) != day)
    return 1;
  auto u = clock_cast<utc_clock>(day);
  if (u.time_since_epoch() != seconds(946684822))
    return 2;
  auto tai = clock_cast<tai_clock>(day);
  if (tai_clock::to_utc(tai) != u)
    return 3;
  auto gps = clock_cast<gps_clock>(tai);
  if (gps_clock::to_utc(gps) != u)
    return 4;
  auto file = clock_cast<file_clock>(gps);
  if (file_clock::to_sys(file) != day)
    return 5;
  if (clock_cast<tai_clock>(file) != tai)
    return 6;
  return 42;
}
