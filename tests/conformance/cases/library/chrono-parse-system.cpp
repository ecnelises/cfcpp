/* cf-test
purpose = "Combine date and fractional time fields with a named zone and a negative offset."
clauses = ["time.parse", "time.clock.system.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;
int main() {
  std::istringstream s("Wed 2024-02-28 16:30:59.257 -02:30 Etc/GMT+1");
  sys_time<milliseconds> t;
  std::string z;
  minutes m;
  s >> parse("%a %F %T %Ez %Z", t, z, m);
  if (s.fail())
    return 1;
  if (z != "Etc/GMT+1" || m != minutes(-150))
    return 2;
  return t == sys_days{year(2024) / 2 / 28} + hours(19) + seconds(59) +
                     milliseconds(257)
             ? 42
             : 4;
}
