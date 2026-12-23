/* cf-test
purpose = "Check atomic epochs and avoid tick overflow when locating an insertion."
clauses = ["time.clock.gps.overview", "time.clock.utc.members", "time.clock.tai.members", "time.clock.utc.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::literals::chrono_literals;
int main() {
  auto mid = utc_clock::from_sys(sys_days{2000y / January / 1});
  if (mid.time_since_epoch() != 946684822s)
    return 1;
  auto y = gps_clock::from_utc(utc_clock::from_sys(sys_days{1980y / 1 / 6}));
  if (y.time_since_epoch() != 0s)
    return 2;
  if (tai_clock::from_utc(utc_seconds{}).time_since_epoch() != 378691210s)
    return 3;
  using D = duration<double>;
  utc_time<D> u{D(1483228826.25)};
  auto v = utc_clock::to_sys(u);
  if (v.time_since_epoch().count() != 1483228799.9999997615814208984375)
    return 4;
  if (get_leap_second_info(utc_time<duration<long long, std::atto>>{
                               duration<long long, std::atto>::max()})
          .elapsed != 0s)
    return 5;
  if (get_leap_second_info(utc_time<days>{days::max()}).elapsed != 27s)
    return 6;
  return 42;
}
