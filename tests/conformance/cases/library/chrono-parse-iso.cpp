/* cf-test
purpose = "Decode the last Sunday of a 53-week ISO year."
clauses = ["time.parse", "time.cal.ymd.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;
int main() {
  std::istringstream s("2020-W53-7");
  year_month_day d;
  s >> parse("%G-W%V-%u", d);
  return !s.fail() && d == year(2021) / 1 / 3 ? 42 : 1;
}
