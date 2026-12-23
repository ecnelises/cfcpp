/* cf-test
purpose = "A converting constructor preserves the zone and permits finer precision."
clauses = ["time.zone.zonedtime.ctor", "time.zone.zonedtime.overview", "time.zone.zonedtime.members", "time.zone.zonedtime.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  zoned_time<hours> a("US/Pacific", sys_time<hours>{hours(13)});
  zoned_time<milliseconds> b = a;
  static_assert(std::is_same_v<decltype(a)::duration, seconds>);
  static_assert(!std::is_convertible_v<decltype(b), decltype(a)>);
  static_assert(!std::is_convertible_v<decltype(a), local_seconds>);
  return b == a && b.get_time_zone() == locate_zone("America/Los_Angeles") ? 42
                                                                           : 1;
}
