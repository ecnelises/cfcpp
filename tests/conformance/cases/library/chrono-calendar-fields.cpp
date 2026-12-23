/* cf-test
purpose = "Compute cyclic field arithmetic, weekday encodings and indexed weekdays."
clauses = ["time.cal.day", "time.cal.month", "time.cal.year", "time.cal.wd", "time.cal.wdidx", "time.cal.wdlast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
static_assert(1d + days(2) == 3d);
static_assert(1d - 31d == days(-30));
static_assert(January - months(1) == December);
static_assert(December + months(27) == March);
static_assert(January - December == months(1));
static_assert((2024y).is_leap() && !(1900y).is_leap());
static_assert(-1y + years(2) == 1y);
static_assert(weekday(sys_days{}) == Thursday &&
              weekday(local_days(days(-1))) == Wednesday);
static_assert(Sunday == weekday(7) && Sunday - Monday == days(6));
static_assert(Saturday[5].ok() && Monday[last].weekday() == Monday);
static_assert(Friday[4] == weekday_indexed(Friday, 4));
int main() { return int(2022y - years(1980)); }
