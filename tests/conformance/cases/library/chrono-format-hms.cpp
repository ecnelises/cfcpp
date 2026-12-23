/* cf-test
purpose = "An hour-minute-second value supplies fraction, twelve-hour and 24-hour fields."
clauses = ["time.format", "time.hms"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = hh_mm_ss(-13h - 6min - 7s - 987us);
  auto s = std::format("{:%OH %OI:%OM:%OS %p %R} {}", t, t);
  return s == "-13 01:06:07.000987 PM 13:06 -13:06:07.000987" ? 42 : 1;
}
