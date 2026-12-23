/* cf-test
purpose = "Split positive and negative durations without overflowing the intermediate second count."
clauses = ["time.hms.members", "time.hms.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
constexpr hh_mm_ss t{-4083007ms};
static_assert(t.hours() == 1h && t.minutes() == 8min && t.seconds() == 3s &&
              t.subseconds() == 7ms);
static_assert(t.is_negative() && t.to_duration() == -4083007ms);
static_assert(hh_mm_ss<duration<int, std::ratio<1, 3>>>::fractional_width == 6);
static_assert(hh_mm_ss<duration<int, std::ratio<1, 125>>>::fractional_width ==
              3);
static_assert(hh_mm_ss<duration<long long, std::atto>>::fractional_width == 18);
constexpr hh_mm_ss negative{milliseconds::min()};
static_assert(negative.to_duration() == milliseconds::min());
static_assert(hh_mm_ss{hours::max()}.hours() == hours::max());
static_assert(hh_mm_ss{duration<int, std::ratio<2, 3>>(2)}.subseconds() ==
              333333us);
int main() { return int(hh_mm_ss{42s}.to_duration().count()); }
