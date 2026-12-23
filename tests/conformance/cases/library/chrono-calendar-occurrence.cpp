/* cf-test
purpose = "Resolve weekday occurrences including the zeroth, last and missing fifth weekday."
clauses = ["time.cal.ymwd.members", "time.cal.ymwdlast", "time.cal.operators"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
constexpr auto fifth = 2024y / February / Thursday[5];
static_assert(fifth.ok() && !(2024y / 2 / Friday[5]).ok());
static_assert(sys_days(fifth) == sys_days{2024y / February / 29});
static_assert(sys_days{2024y / 2 / Thursday[last]} == sys_days(fifth));
static_assert(year_month_weekday(sys_days(fifth)) == fifth);
static_assert(year_month_day{local_days(fifth)} == 2024y / February / 29);
static_assert(year_month_day{sys_days{2024y / February / Thursday[0]}} ==
              2024y / January / 25);
int main() { return year_month_day{sys_days{fifth}}.day() == 29d ? 42 : 1; }
