/* cf-test
purpose = "Partial calendars expose only the information present in their components."
clauses = ["time.format", "time.cal.day", "time.cal.month", "time.cal.ym", "time.cal.md", "time.cal.mdlast", "time.cal.mwdlast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto s = std::format("{:%e} {:%B} {:%Y/%Om} {:%m-%d} {:%h} {:%B %A}", day(3),
                       June, 2025y / 1, August / 14d, September / last,
                       October / Friday[last]);
  return s == " 3 June 2025/01 08-14 Sep October Friday" ? 42 : 1;
}
