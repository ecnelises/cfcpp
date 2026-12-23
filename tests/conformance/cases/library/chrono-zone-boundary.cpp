/* cf-test
purpose = "Change offsets exactly at the UTC transition with nanosecond resolution."
clauses = ["time.zone.members", "time.zone.info.sys"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("America/New_York");
  auto at = sys_days{2024y / March / 10} + 7h;
  auto a = z->get_info(at - 1ns), b = z->get_info(at);
  if (a.end != at || b.begin != at || a.offset != -5h || b.offset != -4h)
    return 1;
  if (a.abbrev != "EST" || b.abbrev != "EDT" || b.save != 60min)
    return 2;
  if (z->to_local(at) - z->to_local(at - 1ns) != 1h + 1ns)
    return 3;
  return b.end == sys_days{2024y / November / 3} + 6h ? 42 : 4;
}
