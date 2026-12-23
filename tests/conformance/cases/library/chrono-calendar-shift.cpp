/* cf-test
purpose = "Keep date selections unchanged during year and month arithmetic."
clauses = ["time.cal.ymd.nonmembers", "time.cal.ymdlast.nonmembers", "time.cal.ymwd.nonmembers", "time.cal.ymwdlast.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

constexpr bool check() {
  auto a = 2024y / 2 / last;
  a -= years(1);
  if (a.day() != 28d || (years(1) + a).day() != 29d)
    return false;
  a += months(11);
  if (a != 2024y / 1 / last || (a - months(12)).year() != 2023y)
    return false;
  auto b = 2024y / 1 / Monday[2];
  b += months(-3);
  b -= years(1);
  auto c = 2024y / 1 / Wednesday[last];
  c -= months(1);
  c += years(1);
  return b == 2022y / 10 / Monday[2] && c == 2024y / 12 / Wednesday[last] &&
         year_month_day(sys_days(c)) == 2024y / 12 / 25;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
