/* cf-test
purpose = "Stream insertion pads the complete timestamp including fractional seconds and abbreviation."
clauses = ["time.zone.zonedtime.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  auto t = sys_days{year(2004) / 3 / 10} + hours(1) + milliseconds(32);
  zoned_time a("Asia/Kolkata", t);
  std::ostringstream s;
  s.fill('*');
  s.width(30);
  s << a;
  return s.width() == 0 && s.str() == "***2004-03-10 06:30:00.032 IST" ? 42 : 1;
}
