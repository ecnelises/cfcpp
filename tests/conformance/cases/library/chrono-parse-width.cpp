/* cf-test
purpose = "Numeric field widths bound reads and leave the next character in the buffer."
clauses = ["time.parse", "time.clock.system.nonmembers", "time.cal.day.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in("12345-1-2 010203.456782!");
  sys_time<microseconds> t;
  in >> parse("%5F %2H%2M%8S", t);
  auto u = sys_days{year(12345) / 1 / 2} + hours(1) + minutes(2) +
           microseconds(3456780);
  if (!in || in.get() != '2' || t != u)
    return 1;
  std::istringstream a("2020");
  year y;
  a >> parse("%Y", y);
  if (!a.good())
    return 2;
  std::istringstream b("2");
  day d;
  b >> parse("%d", d);
  return b.eof() && !b.fail() && d == day(2) ? 42 : 3;
}
