/* cf-test
purpose = "The magnitude of the minimum duration fits in the unsigned count domain."
clauses = ["time.format", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto d = nanoseconds::min();
  return std::format("{:%Q%q %j %T}", d) ==
                 "-9223372036854775808ns 106751 23:47:16.854775808"
             ? 42
             : 1;
}
