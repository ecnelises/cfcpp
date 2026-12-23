/* cf-test
purpose = "Preserve the complete specified Gregorian year range when converting to day counts."
clauses = ["time.cal.year", "time.cal.ymd.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

constexpr auto start = year::min() / 1 / 1;
constexpr auto end = year::max() / 12 / 31;
static_assert(start.year() == -32767y && end.year() == 32767y);
static_assert(sys_days(start).time_since_epoch() == days(-12687428));
static_assert(sys_days(end).time_since_epoch() == days(11248737));
static_assert(year_month_day(sys_days(start)) == start &&
              year_month_day(sys_days(end)) == end);
static_assert((0y / 2 / 29).ok() && !(-100y / 2 / 29).ok() &&
              (-400y / 2 / 29).ok());
static_assert(sys_days(0y / 1 / 1) - sys_days(-1y / 12 / 31) == days(1));
int main() { return 42; }
