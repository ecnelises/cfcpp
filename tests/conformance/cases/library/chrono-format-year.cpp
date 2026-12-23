/* cf-test
purpose = "Floor a negative century and retain the unsigned year suffix."
clauses = ["time.format", "time.cal.year", "time.cal.wd"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;
int main() {
  auto s = std::format("{:%C %y %Y %D} {:%A %a %h %B %j %w %u}", -1976y / 6 / 1,
                       2024y / 2 / 29);
  return s == "-20 76 -1976 06/01/76 Thursday Thu Feb February 060 4 4" ? 42
                                                                        : 1;
}
