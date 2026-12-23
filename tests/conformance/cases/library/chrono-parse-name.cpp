/* cf-test
purpose = "A zone word accepts slashes and signs and stops before punctuation."
clauses = ["time.parse", "time.cal.year.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in("2010 Etc/GMT+7!2022");
  year y;
  std::string zone;
  in >> parse("%Y %Z", y, zone);
  if (!in || zone != "Etc/GMT+7" || in.peek() != '!')
    return 1;
  minutes delta(143);
  in >> parse("!%Y", y, zone, delta);
  return in && y == year(2022) && zone == "Etc/GMT+7" && delta == minutes(143)
             ? 42
             : 2;
}
