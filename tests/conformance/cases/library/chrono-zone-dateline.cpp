/* cf-test
purpose = "Identify a whole skipped civil day in Apia."
clauses = ["time.zone.info.local", "time.zone.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto zone = locate_zone("Pacific/Apia");
  auto skip = local_days{2011y / December / 30};
  auto i = zone->get_info(skip);
  if (i.result != local_info::nonexistent ||
      i.second.offset - i.first.offset != 24h)
    return 1;
  if (zone->get_info(skip + 24h - 1ms).result != local_info::nonexistent)
    return 2;
  auto limit = zone->to_sys(skip, choose::latest);
  return zone->to_local(limit) == skip + days(1) ? 42 : 3;
}
