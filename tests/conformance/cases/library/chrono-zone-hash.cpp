/* cf-test
purpose = "Hash leap-second objects by effective date."
clauses = ["time.hash", "time.zone.leap.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto &db = get_tzdb();
  auto a = db.leap_seconds[0];
  auto b = a;
  std::hash<leap_second> h;
  return h(a) == h(b) ? 42 : 1;
}
