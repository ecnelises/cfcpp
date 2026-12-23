/* cf-test
purpose = "The file clock reports UTC and the default date-only output omits midnight."
clauses = ["time.format", "time.clock.file", "time.clock.system", "time.clock.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto s = std::format("{:%FT%T%Oz %Z} {} {}", file_time<milliseconds>{-1ms},
                       sys_days{}, local_days{});
  return s == "1969-12-31T23:59:59.999+00:00 UTC 1970-01-01 1970-01-01" ? 42
                                                                        : 1;
}
