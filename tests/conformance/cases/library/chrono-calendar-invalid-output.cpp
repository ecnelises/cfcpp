/* cf-test
purpose = "Include the invalid field or index in diagnostic stream output."
clauses = ["time.cal.md", "time.cal.month.nonmembers", "time.cal.wd.nonmembers", "time.cal.wdidx.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::ostringstream o;
  o << day(0) << ' ' << month(13) << ' ' << weekday(10) << ' ' << Wednesday[6];
  return o.str() == "00 is not a valid day 13 is not a valid month 10 is not a "
                    "valid weekday Wed[6 is not a valid index]"
             ? 42
             : 1;
}
