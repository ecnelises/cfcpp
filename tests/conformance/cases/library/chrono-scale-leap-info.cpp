/* cf-test
purpose = "Check the exact start and end of the first insertion down to nanoseconds."
clauses = ["time.clock.utc.nonmembers", "time.clock.utc.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  auto end = utc_clock::from_sys(sys_days{year(1972) / 7 / 1});
  auto start = end - seconds(1);
  auto a = get_leap_second_info(start - nanoseconds(1));
  auto b = get_leap_second_info(start);
  auto c = get_leap_second_info(end - nanoseconds(1));
  auto d = get_leap_second_info(end);
  if (a.is_leap_second || a.elapsed != seconds(0) || d.is_leap_second ||
      d.elapsed != seconds(1))
    return 1;
  return b.is_leap_second && c.is_leap_second && b.elapsed == seconds(1) &&
                 c.elapsed == seconds(1)
             ? 42
             : 2;
}
