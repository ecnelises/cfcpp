/* cf-test
purpose = "A leap day and the last ordinal in a year require the correct leap status."
clauses = ["time.parse", "time.cal.ymd.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  year_month_day d{year(2000) / January / 1};
  std::istringstream a("060 2000");
  if (!(a >> parse("%j %Y", d)) || d != year(2000) / February / 29)
    return 1;
  std::istringstream b("1900-366");
  if (b >> parse("%Y-%j", d))
    return 2;
  return d == year(2000) / February / 29 ? 42 : 3;
}
