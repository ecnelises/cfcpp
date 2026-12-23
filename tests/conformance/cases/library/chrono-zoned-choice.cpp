/* cf-test
purpose = "Changing the zone of an existing instant ignores the disambiguation policy."
clauses = ["time.zone.zonedtime.overview", "time.zone.zonedtime.ctor", "time.zone.zonedtime.members", "time.zone.zonedtime.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  auto t =
      sys_days{year(2024) / 11 / 3} + hours(6) + minutes(30) + milliseconds(13);
  zoned_time x("UTC", t);
  zoned_time a("America/New_York", x, choose::earliest);
  zoned_time b(locate_zone("America/New_York"), x, choose::latest);
  static_assert(std::is_same_v<decltype(a), zoned_time<milliseconds>>);
  return a == b && a.get_info().abbrev == "EST" && a.get_sys_time() == t ? 42
                                                                         : 1;
}
