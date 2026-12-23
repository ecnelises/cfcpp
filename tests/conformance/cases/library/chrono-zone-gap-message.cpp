/* cf-test
purpose = "Explain a clock gap with its local boundaries and system instant."
clauses = ["time.zone.exception.nonexist", "time.zone.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto zone = locate_zone("America/New_York");
  auto t = local_days{2016y / March / 13} + 2h + 30min;
  try {
    zone->to_sys(t);
  } catch (const nonexistent_local_time &e) {
    return std::string_view(e.what()) ==
                   "2016-03-13 02:30:00 is in a gap between\n"
                   "2016-03-13 02:00:00 EST and\n2016-03-13 03:00:00 EDT which "
                   "are both equivalent to\n"
                   "2016-03-13 07:00:00 UTC"
               ? 42
               : 1;
  }
  return 2;
}
