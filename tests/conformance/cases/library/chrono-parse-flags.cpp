/* cf-test
purpose = "C locale dates, alternative modifiers and a redundant weekday validate the result."
clauses = ["time.parse", "time.clock.system.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream s(
      "Sat Mar  2 07:34:57 2024;03/02/24 07:34:57;03/02/24 07:34:57");
  sys_seconds t, u, v;
  s >> parse("%Ec;", t) >> parse("%Ex %EX;", u) >> parse("%D %OH:%OM:%OS", v);
  return s && t == u && t == v &&
                 t == sys_days{year(2024) / 3 / 2} + hours(7) + minutes(34) +
                          seconds(57)
             ? 42
             : 1;
}
