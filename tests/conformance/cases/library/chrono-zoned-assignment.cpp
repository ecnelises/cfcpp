/* cf-test
purpose = "Assignment and explicit local conversion preserve the zone and precision."
clauses = ["time.zone.zonedtime.ctor", "time.zone.zonedtime.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  zoned_time<milliseconds> a("Asia/Kathmandu");
  auto z = a.get_time_zone();
  auto t = sys_days{year(2001) / 1 / 1} + milliseconds(4);
  if (&(a = t) != &a || a.get_time_zone() != z)
    return 1;
  sys_time<milliseconds> u = a;
  if (u != t)
    return 2;
  auto l = static_cast<local_time<milliseconds>>(a);
  if (l.time_since_epoch() - t.time_since_epoch() != minutes(345))
    return 3;
  auto d = l + seconds(12);
  return &(a = d) == &a && a.get_sys_time() == t + seconds(12) &&
                 a.get_time_zone() == z
             ? 42
             : 4;
}
