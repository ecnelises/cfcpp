/* cf-test
purpose = "Indexed and last weekdays resolve to full dates when the year and month are known."
clauses = ["time.format", "time.cal.ymwd", "time.cal.ymwdlast", "time.cal.ymdlast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto s = std::format("{:%F} {:%F} {:%F} {:%a}", 2024y / 2 / Thursday[5],
                       2023y / 2 / Thursday[last], 2024y / February / last,
                       Sunday[7]);
  return s == "2024-02-29 2023-02-23 2024-02-29 Sun" ? 42 : 1;
}
