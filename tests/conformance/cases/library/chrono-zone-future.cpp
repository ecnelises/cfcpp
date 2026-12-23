/* cf-test
purpose = "Use a last-weekday rule after the explicit transition table ends."
clauses = ["time.zone.info.sys", "time.zone.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("Europe/Berlin");
  auto t = sys_days{2400y / March / Sunday[last]} + 1h;
  auto a = z->get_info(t - 1s), b = z->get_info(t);
  if (a.offset != 1h || b.offset != 2h || b.save != 60min)
    return 1;
  if (a.end != t || b.begin != t)
    return 2;
  return b.end == sys_days{2400y / October / Sunday[last]} + 1h ? 42 : 3;
}
