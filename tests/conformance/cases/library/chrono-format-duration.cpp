/* cf-test
purpose = "A negative duration uses a single sign across the clock, count and suffix."
clauses = ["time.format", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;
int main() {
  auto d = -10025ms;
  return std::format("{:%T %Q%q}", d) == "-00:00:10.025 10025ms" ? 42 : 1;
}
