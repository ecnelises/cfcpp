/* cf-test
purpose = "Keep local coordinates separate from system time points."
clauses = ["time.clock.local", "time.clock.system.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
static_assert(!std::is_convertible_v<local_days, sys_days>);
static_assert(!std::is_constructible_v<local_seconds, sys_seconds>);
static_assert(std::is_same_v<local_time<days>, local_days>);
constexpr local_days d(days(-1));
constexpr local_seconds p = d + 7h + 42s;
static_assert(floor<days>(p) == d);
static_assert(p.time_since_epoch() == seconds(-61158));
int main() { return (p - d - 7h).count(); }
