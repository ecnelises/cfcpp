/* cf-test
purpose = "Reject incomplete, contradictory and unrepresentable data without modifying a duration."
clauses = ["time.parse", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

bool invalid(const char *s, const char *fmt) {
  std::istringstream in(s);
  seconds v(113);
  from_stream(in, fmt, v);
  return in.fail() && v == seconds(113);
}
int main() {
  if (!invalid("Sun 00", "%a %S") || !invalid("00:00:60", "%T"))
    return 1;
  if (!invalid("23 09 PM", "%H %I %p") || !invalid("12:06:00%", "%T%%n"))
    return 2;
  if (!invalid("23 +12:70", "%M %Ez") || !invalid("59 58", "%S %S"))
    return 3;
  if (!invalid("GMT", "%Z") || !invalid("18446744073709551616", "%20j"))
    return 4;
  return invalid("99:99:99", "%T") ? 42 : 5;
}
