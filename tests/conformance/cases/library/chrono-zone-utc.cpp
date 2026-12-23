/* cf-test
purpose = "Observe a fixed zone at negative and subsecond system times."
clauses = ["time.zone.members", "time.zone.info.sys"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("UTC");
  auto t = sys_time<milliseconds>(-1234ms);
  auto r = z->get_info(t);
  if (r.offset != 0s || r.save != 0min || r.abbrev != "UTC" || r.begin > t ||
      r.end <= t)
    return 1;
  auto lt = z->to_local(t);
  static_assert(std::is_same_v<decltype(lt), local_time<milliseconds>>);
  return z->to_sys(lt) == t && lt.time_since_epoch() == -1234ms ? 42 : 2;
}
