/* cf-test
purpose = "Print the same instant on three scales including the positive leap second."
clauses = ["time.clock.utc.nonmembers", "time.clock.tai.nonmembers", "time.clock.gps.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;
int main() {
  std::ostringstream s;
  auto mid = clock_cast<utc_clock>(sys_days{year(2015) / July / 1});
  auto leap = mid - milliseconds(750);
  s << leap << ' ' << mid << ' ' << clock_cast<tai_clock>(leap) << ' '
    << clock_cast<gps_clock>(leap);
  if (s.str() != "2015-06-30 23:59:60.250 2015-07-01 00:00:00 2015-07-01 "
                 "00:00:35.250 2015-07-01 00:00:16.250")
    return 1;
  std::wostringstream w;
  w << tai_seconds{} << L' ' << gps_seconds{};
  return w.str() == L"1958-01-01 00:00:00 1980-01-06 00:00:00" ? 42 : 2;
}
