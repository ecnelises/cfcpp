/* cf-test
purpose = "Zoned times with equal handles and timestamps have equal hashes."
clauses = ["time.hash", "time.zone.zonedtime.nonmembers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  using H = std::hash<zoned_seconds>;
  zoned_seconds x("Europe/Lisbon", sys_seconds{seconds(-372)});
  zoned_seconds y(x.get_time_zone(), x);
  return H{}(x) == H{}(y) ? 42 : 1;
}
