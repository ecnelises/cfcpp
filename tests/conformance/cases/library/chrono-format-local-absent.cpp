/* cf-test
purpose = "A local timestamp wrapper reports absent abbreviations and absent offsets separately."
clauses = ["time.format", "time.clock.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  std::string z = "Z";
  seconds off{0};
  local_seconds t{-1s};
  try {
    (void)std::format("{:%Z}", local_time_format(t, nullptr, &off));
    return 1;
  } catch (const std::format_error &) {
  }
  try {
    (void)std::format("{:%Ez}", local_time_format(t, &z));
    return 2;
  } catch (const std::format_error &) {
  }
  try {
    (void)std::format("{}", local_time_format(t));
    return 3;
  } catch (const std::format_error &) {
  }
  return std::format("{:%FT%T}", local_time_format(t)) == "1969-12-31T23:59:59"
             ? 42
             : 4;
}
