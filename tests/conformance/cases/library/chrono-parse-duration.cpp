/* cf-test
purpose = "The locale twelve-hour clock combines subseconds and a case-insensitive designation."
clauses = ["time.parse", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;
int main() {
  std::istringstream s("11:30:45.6 PM");
  milliseconds t;
  from_stream(s, "%r", t);
  return !s.fail() && t == hours(23) + minutes(30) + milliseconds(45600) ? 42
                                                                         : 1;
}
