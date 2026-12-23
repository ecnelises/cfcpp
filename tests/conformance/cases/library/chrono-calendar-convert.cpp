/* cf-test
purpose = "Convert between field-based dates and day counts including invalid days."
clauses = ["time.cal.ymd.members", "time.cal.ymdlast", "time.cal.operators"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
constexpr year_month_day d = 2024y / February / 29;
static_assert(d.ok() && d.year() == 2024y && d.month() == February &&
              d.day() == 29d);
static_assert(year_month_day{2024y / 2 / last} == d);
static_assert(1970y / January / 1 == year_month_day(sys_days{}));
static_assert(sys_days{d}.time_since_epoch() == days(19782));
static_assert(year_month_day{sys_days{2024y / 2 / 30}} == 2024y / March / 1);
static_assert(!((2024y / 3 / 31) - months(1)).ok());
static_assert(!((2024y / 2 / 29) + years(1)).ok());
static_assert(2024y / 2 / 28 < d && d < 2025y / 1 / 1);
int main() {
  sys_days p = 2024y / 2 / last;
  return (p - sys_days{2024y / 1 / 18}).count();
}
