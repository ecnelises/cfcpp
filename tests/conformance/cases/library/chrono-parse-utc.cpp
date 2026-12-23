/* cf-test
purpose = "Validate an offset leap second at subsecond precision and reject a false insertion."
clauses = ["time.parse", "time.clock.utc.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  utc_time<milliseconds> x;
  std::istringstream good("2017-01-01 00:59:60.100 +01:00");
  good >> parse("%F %T %Ez", x);
  if (!good || !get_leap_second_info(x).is_leap_second)
    return 1;
  auto target =
      utc_clock::from_sys(sys_days{year(2017) / 1 / 1}) - milliseconds(900);
  if (x != target)
    return 2;
  std::istringstream bad("2017-12-31 23:59:60.000");
  bad >> parse("%F %T", x);
  return bad.fail() && x == target ? 42 : 3;
}
