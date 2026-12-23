/* cf-test
purpose = "Local constructors choose separate instants and changing the zone preserves the instant."
clauses = ["time.zone.zonedtime.overview", "time.zone.zonedtime.ctor", "time.zone.zonedtime.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  auto t = local_days{year(2024) / 11 / 3} + hours(1) + minutes(30);
  zoned_time a("America/New_York", t, choose::earliest);
  zoned_time b(locate_zone("America/New_York"), t, choose::latest);
  if (a.get_local_time() != b.get_local_time() ||
      b.get_sys_time() - a.get_sys_time() != hours(1))
    return 1;
  zoned_time c("UTC", a);
  if (c.get_sys_time() != a.get_sys_time())
    return 2;
  return 42;
}
