/* cf-test
purpose = "A positive leap insertion prints second sixty with the original fraction."
clauses = ["time.format", "time.clock.utc"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = utc_clock::from_sys(sys_days(2017y / 1 / 1)) - 875ms;
  return std::format("{:%FT%T %Z %z}", t) == "2016-12-31T23:59:60.125 UTC +0000"
             ? 42
             : 1;
}
