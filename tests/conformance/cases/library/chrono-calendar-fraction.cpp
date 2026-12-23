/* cf-test
purpose = "Preserve fractional subsecond counts and translate noon and midnight."
clauses = ["time.hms.members", "time.12"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using D = duration<double, std::milli>;
constexpr hh_mm_ss s{D(-3642042.25)};
static_assert(s.is_negative() && s.hours() == 1h && s.seconds() == 42s &&
              s.subseconds() == D(42.25));
static_assert(s.to_duration() == D(-3642042.25));
static_assert(is_am(0h) && !is_am(12h) && is_pm(12h) && !is_pm(24h));
static_assert(make12(0h) == 12h && make12(15h) == 3h &&
              make24(12h, false) == 0h && make24(12h, true) == 12h);
int main() { return s.seconds().count(); }
