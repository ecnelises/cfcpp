/* cf-test
purpose = "Default and named zoned times share the epoch and retain distinct zones."
clauses = ["time.zone.zonedtraits", "time.zone.zonedtime.ctor", "time.zone.zonedtime.members", "time.zone.zonedtime.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  zoned_seconds a{};
  zoned_seconds b("Europe/Paris", sys_seconds{});
  if (a.get_sys_time() != b.get_sys_time())
    return 1;
  if (a == b || a.get_time_zone() != locate_zone("UTC"))
    return 2;
  if (b.get_local_time().time_since_epoch() != hours(1))
    return 3;
  return 42;
}
