/* cf-test
purpose = "The offset is reported and applied to system times and only reported for local times."
clauses = ["time.parse", "time.clock.system.nonmembers", "time.clock.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream in(
      "1970-01-01 +0545 Asia/Kathmandu;1970-01-01 +0545;1970-01-01 05");
  std::string name;
  minutes shift;
  local_seconds t;
  sys_seconds u, v;
  in >> parse(std::string("%F %z %Z;"), t, name, shift);
  if (!in || name != "Asia/Kathmandu" || shift != minutes(345) ||
      t != local_seconds{})
    return 1;
  in >> parse("%F %z;", u, shift);
  if (!in || shift != minutes(345) || u.time_since_epoch() != -minutes(345))
    return 2;
  in >> parse(std::string("%F %z"), v, shift);
  return in && !in.fail() && shift == hours(5) &&
                 v.time_since_epoch() == -hours(5)
             ? 42
             : 3;
}
