/* cf-test
purpose = "Names alone deduce zoned seconds for literals and string views."
clauses = ["time.zone.zonedtime.overview", "time.zone.zonedtime.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  std::string_view name = "Europe/Vienna";
  zoned_time a(name);
  zoned_time b("Europe/Vienna");
  zoned_time c(locate_zone(name));
  static_assert(std::is_same_v<decltype(a), zoned_seconds>);
  static_assert(std::is_same_v<decltype(b), zoned_seconds>);
  static_assert(std::is_same_v<decltype(c), zoned_seconds>);
  return a == b && b == c ? 42 : 1;
}
