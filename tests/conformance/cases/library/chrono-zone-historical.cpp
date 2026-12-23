/* cf-test
purpose = "Use second-level historical offsets and floor negative fractional timestamps."
clauses = ["time.zone.info.sys", "time.zone.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("Europe/Paris");
  auto end = sys_days{1911y / March / 10} + 23h + 50min + 39s;
  auto a = z->get_info(end - 1ms);
  auto b = z->get_info(end);
  if (a.end != end || b.begin != end || a.offset != 561s || b.offset != 0s)
    return 1;
  return z->to_local(end - 1ms) == local_days{1911y / March / 11} - 1ms ? 42
                                                                        : 2;
}
