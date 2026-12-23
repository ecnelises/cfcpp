/* cf-test
purpose = "A system timestamp exposes its UTC abbreviation and full calendar fields."
clauses = ["time.format", "time.clock.system"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;
int main() {
  auto t = sys_days(2024y / February / 29d) + 15h + 45min;
  return std::format("{:%F %T %Z}", t) == "2024-02-29 15:45:00 UTC" ? 42 : 1;
}
