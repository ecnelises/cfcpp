/* cf-test
purpose = "Preserve trivial copyability and explicit local calendar conversions."
clauses = ["time.cal.ymd.overview", "time.cal.ymwd.overview", "time.cal.wd.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

static_assert(std::is_standard_layout_v<year_month_day>);
static_assert(std::is_trivially_copyable_v<year_month_day>);
static_assert(std::is_trivially_copyable_v<year_month_weekday_last>);
static_assert(std::is_convertible_v<sys_days, weekday> &&
              !std::is_convertible_v<local_days, weekday>);
static_assert(std::is_convertible_v<sys_days, year_month_day> &&
              !std::is_convertible_v<local_days, year_month_day>);
static_assert(std::is_convertible_v<year_month_day_last, year_month_day>);
static_assert(!std::is_convertible_v<year_month_day_last, local_days> &&
              std::is_constructible_v<local_days, year_month_day_last>);
static_assert(!std::is_default_constructible_v<weekday_last>);
int main() { return 42; }
