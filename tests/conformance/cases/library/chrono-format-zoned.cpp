/* cf-test
purpose = "Zoned formatting uses the active transition and both offset modifiers."
clauses = ["time.format", "time.zone.zonedtime.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;
int main() {
  auto t = sys_days(2024y / 7 / 4) + 12h + 30min;
  zoned_time z("America/New_York", t);
  return std::format("{} {:%Ez} {:%Oz}", z, z, z) ==
                 "2024-07-04 08:30:00 EDT -04:00 -04:00"
             ? 42
             : 1;
}
