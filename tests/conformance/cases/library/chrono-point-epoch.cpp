/* cf-test
purpose = "Compare custom-clock time points across the epoch and round a negative interval."
clauses = ["time.point.cons", "time.point.observer", "time.point.comparisons", "time.point.nonmember", "time.point.cast", "time.traits.is.clock"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
struct C {
  using rep = seconds::rep;
  using period = seconds::period;
  using duration = seconds;
  using time_point = std::chrono::time_point<C, duration>;
  static constexpr bool is_steady = true;
  static time_point now();
};
static_assert(is_clock_v<C>);
static_assert(!is_clock_v<int>);
constexpr time_point<C> base;
static_assert(base.time_since_epoch() == 0s);
static_assert((1min + base) - base == 60s);
constexpr auto t = base - 1500ms;
static_assert(t < base);
static_assert((t <=> base) < 0);
static_assert(round<seconds>(t) - base == -2s);
int main() { return (base + 42s).time_since_epoch().count(); }
