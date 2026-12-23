/* cf-test
purpose = "Read day, month, weekday, month-day and year-month values from one stream."
clauses = ["time.parse", "time.cal.day.nonmembers", "time.cal.month.nonmembers", "time.cal.wd.nonmembers", "time.cal.md.nonmembers", "time.cal.ym.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in("7 /sEpTEMBER/sun/2-29/203404!");
  day d;
  month m;
  weekday wd;
  month_day md;
  year_month ym;
  in >> parse("%Od /", d) >> parse("%B/", m) >> parse("%A/", wd) >>
      parse("%Om-%d/", md) >> parse("%Y%m", ym);
  return in && in.peek() == '!' && d == day(7) && m == September &&
                 wd == Sunday && md == February / 29 && ym == year(2034) / April
             ? 42
             : 1;
}
