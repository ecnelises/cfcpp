/* cf-test
purpose = "Deduction promotes day precision and converts names to zone pointers."
clauses = ["time.zone.zonedtime.overview", "time.zone.zonedtime.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  auto t = sys_days{year(2020) / 1 / 1};
  zoned_time a{};
  zoned_time b(t);
  zoned_time c("Europe/Paris", t);
  zoned_time d(locate_zone("UTC"), t);
  static_assert(std::is_same_v<decltype(a), zoned_seconds>);
  static_assert(std::is_same_v<decltype(b), zoned_seconds>);
  static_assert(std::is_same_v<decltype(c), zoned_seconds>);
  static_assert(std::is_same_v<decltype(d), zoned_seconds>);
  return b == d && c != b ? 42 : 1;
}
