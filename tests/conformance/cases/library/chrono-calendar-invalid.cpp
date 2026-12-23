/* cf-test
purpose = "Check stored invalid fields before and after cyclic arithmetic."
clauses = ["time.cal.day.members", "time.cal.month.members", "time.cal.year.members", "time.cal.wd.members", "time.cal.wdidx.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

static_assert(!day(0).ok() && !day(255).ok() && unsigned(day(255)) == 255);
static_assert(!month(0).ok() && !month(13).ok() && unsigned(month(255)) == 255);
static_assert(!weekday(8).ok() && weekday(255).c_encoding() == 255);
static_assert(weekday(7).iso_encoding() == 7 && weekday(0).iso_encoding() == 7);
static_assert(month(0) + months(0) == December &&
              month(13) - months(12) == January);
static_assert(weekday(8) + days(0) == Monday);
static_assert(!Friday[0].ok() && !Friday[6].ok() && !weekday(9)[last].ok());
static_assert(!year(-32768).ok());
int main() { return 42; }
