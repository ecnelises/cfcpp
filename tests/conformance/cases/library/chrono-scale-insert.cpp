/* cf-test
purpose = "Collapse a positive leap second to the last system tick and retain it in atomic clocks."
clauses = ["time.clock.utc.members", "time.clock.utc.nonmembers", "time.clock.gps.members", "time.clock.tai.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  auto t = sys_days{year(2017) / January / 1};
  auto u = utc_clock::from_sys(t);
  auto leap = u - milliseconds(7);
  auto info = get_leap_second_info(leap);
  if (!info.is_leap_second || info.elapsed != seconds(27))
    return 1;
  auto s = utc_clock::to_sys(leap);
  if (s != t - milliseconds(1))
    return 2;
  if (utc_clock::to_sys(u) != t)
    return 3;
  auto gps = gps_clock::from_utc(leap);
  if (gps_clock::to_utc(gps) != leap)
    return 4;
  auto tai = tai_clock::from_utc(leap);
  if (tai_clock::to_utc(tai) != leap)
    return 5;
  return 42;
}
