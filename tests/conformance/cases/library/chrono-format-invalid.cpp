/* cf-test
purpose = "Numeric fields remain available when a name or a derived weekday is invalid."
clauses = ["time.format", "time.cal.wd", "time.cal.month"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  try {
    (void)std::format("{:%A}", weekday{8});
    return 1;
  } catch (const std::format_error &) {
  }
  try {
    (void)std::format("{:%b}", month{13});
    return 2;
  } catch (const std::format_error &) {
  }
  try {
    (void)std::format("{:%a}", 2023y / 2 / 29);
    return 3;
  } catch (const std::format_error &) {
  }
  return std::format("{:%m} {:%d}", month{13}, day{0}) == "13 00" ? 42 : 4;
}
