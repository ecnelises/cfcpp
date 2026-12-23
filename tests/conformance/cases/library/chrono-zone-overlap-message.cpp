/* cf-test
purpose = "Identify the two possible instants in an ambiguous local time exception."
clauses = ["time.zone.exception.ambig", "time.zone.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto zone = locate_zone("America/New_York");
  auto t = local_days{2016y / November / 6} + 1h + 30min;
  try {
    zone->to_sys(t);
  } catch (const ambiguous_local_time &e) {
    return std::string_view(e.what()) ==
                   "2016-11-06 01:30:00 is ambiguous. It could be\n"
                   "2016-11-06 01:30:00 EDT == 2016-11-06 05:30:00 UTC or\n"
                   "2016-11-06 01:30:00 EST == 2016-11-06 06:30:00 UTC"
               ? 42
               : 1;
  }
  return 2;
}
