/* cf-test
purpose = "Apply a southern half-hour transition in April."
clauses = ["time.zone.members", "time.zone.info.local", "time.zone.info.sys"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("Australia/Lord_Howe");
  auto t = local_days{2024y / April / 7} + 1h + 45min;
  auto i = z->get_info(t);
  if (i.result != local_info::ambiguous || i.first.save != 30min ||
      i.second.save != 0min)
    return 1;
  if (i.first.offset != 11h || i.second.offset != 10h + 30min)
    return 2;
  return z->to_sys(t, choose::latest) - z->to_sys(t, choose::earliest) == 30min
             ? 42
             : 3;
}
