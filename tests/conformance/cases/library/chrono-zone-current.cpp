/* cf-test
purpose = "Resolve the platform zone name within the current database."
clauses = ["time.zone.db.access", "time.zone.db.tzdb"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto p = current_zone();
  return !p->name().empty() && get_tzdb().locate_zone(p->name()) == p &&
                 get_tzdb().current_zone() == p
             ? 42
             : 1;
}
