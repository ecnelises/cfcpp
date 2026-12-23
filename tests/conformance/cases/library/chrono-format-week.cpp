/* cf-test
purpose = "The week year, ordinal date and two week origins change independently."
clauses = ["time.format", "time.cal.ymd"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = 2021y / January / 1;
  return std::format("{:%G-W%V-%u %g %j %U %W %w}", t) ==
                 "2020-W53-5 20 001 00 00 5"
             ? 42
             : 1;
}
