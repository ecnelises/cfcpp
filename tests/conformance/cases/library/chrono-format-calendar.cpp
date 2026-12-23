/* cf-test
purpose = "Default calendar presentations preserve invalid dates and the last marker."
clauses = ["time.format", "time.cal.ymd", "time.cal.ymdlast", "time.cal.mwd"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto s = std::format("{} / {} / {} / {}", 2023y / 2 / 29, 2024y / 2 / last,
                       March / Friday[2], Monday[last]);
  return s == "2023-02-29 is not a valid date / 2024/Feb/last / Mar/Fri[2] / "
              "Mon[last]"
             ? 42
             : 1;
}
