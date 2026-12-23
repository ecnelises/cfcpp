/* cf-test
purpose = "A skipped local time throws without a choice and assignment retains the old instant."
clauses = ["time.zone.zonedtime.ctor", "time.zone.zonedtime.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  auto t = local_days{year(2023) / 3 / 12} + hours(2) + minutes(33);
  zoned_seconds a("America/New_York");
  try {
    a = t;
    return 1;
  } catch (const nonexistent_local_time &) {
  }
  zoned_time b(a.get_time_zone(), t, choose::latest);
  return a.get_sys_time() == sys_seconds{} &&
                 b.get_local_time() == t + minutes(27)
             ? 42
             : 2;
}
