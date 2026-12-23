/* cf-test
purpose = "The TAI and GPS epochs format as different civil days with zero offsets."
clauses = ["time.format", "time.clock.tai", "time.clock.gps"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto s =
      std::format("{:%F %Z %Ez} {:%F %Z %z}", tai_seconds{}, gps_seconds{});
  return s == "1958-01-01 TAI +00:00 1980-01-06 GPS +0000" ? 42 : 1;
}
