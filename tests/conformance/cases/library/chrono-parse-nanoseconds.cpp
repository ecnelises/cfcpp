/* cf-test
purpose = "Parse both signed nanosecond endpoints exactly and reject overflow."
clauses = ["time.parse", "time.clock.system.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  sys_time<nanoseconds> t;
  std::istringstream in(
      "1677-09-21T00:12:43.145224192 2262-04-11T23:47:16.854775807 "
      "2262-04-11T23:47:16.854775808");
  if (!(in >> parse("%FT%T ", t)) || t.time_since_epoch() != nanoseconds::min())
    return 1;
  if (!(in >> parse("%FT%T ", t)) || t.time_since_epoch() != nanoseconds::max())
    return 2;
  in >> parse("%FT%T", t);
  return in.fail() && t.time_since_epoch() == nanoseconds::max() ? 42 : 3;
}
