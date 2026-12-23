/* cf-test
purpose = "A rational tick count prints its full unit, whole days and fractional seconds."
clauses = ["time.format", "time.hms", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  using ticks = duration<long long, std::ratio<2, 3>>;
  auto t = ticks(129601);
  return std::format("{:%Q%q / %j %T}", t) == "129601[2/3]s / 1 00:00:00.666666"
             ? 42
             : 1;
}
