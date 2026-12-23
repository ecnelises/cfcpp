/* cf-test
purpose = "Floating duration precision adjusts the count independently of the clock fraction."
clauses = ["time.format", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;
int main() {
  auto d = duration<double, std::milli>(2234.625);
  return std::format("{0:=>12.2} {0:.3%Q%q} {0:%S}", d) ==
                 "===2234.62ms 2234.625ms 02.234"
             ? 42
             : 1;
}
