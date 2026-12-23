/* cf-test
purpose = "Compare system time with the effective dates of leap seconds."
clauses = ["time.zone.leap.members", "time.zone.leap.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto &db = get_tzdb();
  auto a = db.leap_seconds[0];
  auto b = db.leap_seconds[26];
  auto date = sys_days{2017y / January / 1};
  if (a.date() != sys_days{1972y / July / 1} || a.value() != 1s || !(a < b))
    return 1;
  if (!(b == date) || date != b || b.value() != 1s)
    return 2;
  if (!(date - 1ns < b && b < date + 1ns && date >= b && b >= date &&
        date <= b && b <= date))
    return 3;
  return (b <=> date) == std::strong_ordering::equal ? 42 : 4;
}
