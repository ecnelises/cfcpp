/* cf-test
purpose = "Resolve negative centuries and split two-digit years at 69."
clauses = ["time.parse", "time.cal.year.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in("-20 76/68/69/-0001/00");
  year a, b, c, d, e;
  in >> parse("%3C %y/", a) >> parse("%y/", b) >> parse("%Oy/", c) >>
      parse("%5Y/", d) >> parse("%Ey", e);
  if (!in || a != year(-1976) || b != year(2068))
    return 1;
  return c == year(1969) && d == year(-1) && e == year(2000) ? 42 : 2;
}
