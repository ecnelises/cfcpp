/* cf-test
purpose = "Return earlier and later instants for a repeated wall time."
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
  auto t = local_days{2024y / November / 3} + 1h + 30min + 125ms;
  auto i = z->get_info(t);
  if (i.result != local_info::ambiguous || i.first.offset != -4h ||
      i.second.offset != -5h)
    return 1;
  auto a = z->to_sys(t, choose::earliest), b = z->to_sys(t, choose::latest);
  if (b - a != 1h || z->to_local(a) != t || z->to_local(b) != t)
    return 2;
  return a == sys_days{2024y / November / 3} + 5h + 30min + 125ms ? 42 : 3;
}
