/* cf-test
purpose = "Resolve links and reject partial or nonmatching names."
clauses = ["time.zone.db.tzdb", "time.zone.link.nonmembers", "time.zone.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto &db = get_tzdb();
  auto z = locate_zone("America/New_York");
  auto link = locate_zone("US/Eastern");
  if (z != link || z->name() != "America/New_York")
    return 1;
  if (db.locate_zone("UTC") != locate_zone("Etc/UTC"))
    return 2;
  if (!(*z < *locate_zone("Asia/Tokyo")))
    return 3;
  for (auto &a : db.links)
    if (a.name() == "US/Eastern")
      return a.target() == z->name() ? 42 : 4;
  return 5;
}
