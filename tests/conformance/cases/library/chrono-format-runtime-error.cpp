/* cf-test
purpose = "A dynamic chrono format reports unavailable fields through format_error."
clauses = ["time.format", "time.clock.local"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  try {
    (void)std::format(std::dynamic_format("{:%A}"), 2s);
    return 1;
  } catch (const std::format_error &) {
  }
  try {
    (void)std::format(std::dynamic_format("{:%z}"), local_seconds{});
    return 2;
  } catch (const std::format_error &) {
  }
  try {
    (void)std::format(std::dynamic_format("{:%}"), Monday);
    return 3;
  } catch (const std::format_error &) {
  }
  return 42;
}
