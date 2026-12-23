/* cf-test
purpose = "Inspect the sorted zone, link and leap second vectors."
clauses = ["time.zone.db.tzdb", "time.zone.db.access", "time.zone.link.members", "time.zone.leap.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto &db = get_tzdb();
  if (db.zones.size() < 300 || db.links.size() < 200 ||
      db.leap_seconds.size() < 27)
    return 1;
  for (unsigned i = 1; i < db.zones.size(); ++i)
    if (!(db.zones[i - 1] < db.zones[i]))
      return 2;
  for (unsigned i = 1; i < db.links.size(); ++i)
    if (!(db.links[i - 1] < db.links[i]))
      return 3;
  for (unsigned i = 1; i < db.leap_seconds.size(); ++i)
    if (!(db.leap_seconds[i - 1] < db.leap_seconds[i]))
      return 4;
  return db.version.empty() ? 5 : 42;
}
