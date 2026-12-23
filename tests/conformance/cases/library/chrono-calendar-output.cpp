/* cf-test
purpose = "Insert single fields, composite calendar types and invalid date markers."
clauses = ["time.cal.day.nonmembers", "time.cal.year.nonmembers", "time.cal.ymd.nonmembers", "time.cal.wdidx.nonmembers", "time.cal.ymwdlast.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::ostringstream o;
  o << year(7) << " " << February << " " << 3d << " " << (-2y / 1 / 1) << " "
    << (2023y / 2 / 29) << " " << Monday[3] << " " << Monday[last] << " "
    << 2024y / 2 / Monday[last] << " " << 2024y / January / last;
  return o.str() == "0007 Feb 03 -0002-01-01 2023-02-29 is not a valid date "
                    "Mon[3] Mon[last] 2024/Feb/Mon[last] 2024/Jan/last"
             ? 42
             : 1;
}
