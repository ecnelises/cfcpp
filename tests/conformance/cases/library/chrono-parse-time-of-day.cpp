/* cf-test
purpose = "Days and a 12-hour time form a duration and a missing AM or PM is ambiguous."
clauses = ["time.parse", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  seconds value;
  std::istringstream s("012 12:07:23 am;02:30");
  s >> parse("%j %r;", value);
  if (!s || value != days(12) + minutes(7) + seconds(23))
    return 1;
  auto prior = value;
  s >> parse("%I:%M", value);
  return s.fail() && value == prior ? 42 : 2;
}
