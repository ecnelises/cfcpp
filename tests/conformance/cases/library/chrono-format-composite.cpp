/* cf-test
purpose = "Classic alternate date and time forms accept literal newlines, percents and tabs."
clauses = ["time.format", "time.clock.system"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = sys_days(2000y / January / 2) + 13h + 4min + 5s;
  return std::format("{:%Ec%n%Ex %EX%t%r %%}", t) ==
                 "Sun Jan  2 13:04:05 2000\n01/02/00 13:04:05\t01:04:05 PM %"
             ? 42
             : 1;
}
