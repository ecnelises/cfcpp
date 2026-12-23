/* cf-test
purpose = "Map a nonexistent local timestamp to the boundary for both choices."
clauses = ["time.zone.members", "time.zone.info.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("America/New_York");
  auto a = local_days{2024y / March / 10} + 2h;
  auto i = z->get_info(a + 500ms);
  if (i.result != local_info::nonexistent || i.first.end != i.second.begin)
    return 1;
  if (i.first.abbrev != "EST" || i.second.abbrev != "EDT")
    return 2;
  if (z->get_info(a - 1ns).result || z->get_info(a + 1h).result)
    return 3;
  auto b = sys_days{2024y / March / 10} + 7h;
  return z->to_sys(a, choose::earliest) == b &&
                 z->to_sys(a + 1h - 1ns, choose::latest) == b
             ? 42
             : 4;
}
