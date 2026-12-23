/* cf-test
purpose = "A wide local-time format converts a UTF-8 abbreviation and a negative fractional-hour offset."
clauses = ["time.format", "time.clock.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = local_seconds{13h + 15min};
  std::string zone = "時🕛";
  seconds off = -3h - 30min;
  auto v = local_time_format(t, &zone, &off);
  return std::format(L"{} {:%Ez}", v, v) == L"1970-01-01 13:15:00 時🕛 -03:30"
             ? 42
             : 1;
}
