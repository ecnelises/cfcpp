/* cf-test
purpose = "A leap date combines the numeric, weekday and ordinal forms."
clauses = ["time.format", "time.cal.ymd"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;
int main() {
  auto t = 2024y / February / 29d;
  return std::format("{:%F %a %j}", t) == "2024-02-29 Thu 060" ? 42 : 1;
}
