/* cf-test
purpose = "Increment, update and cast a time point across periods with the same clock."
clauses = ["time.point.arithmetic", "time.point.nonmember", "time.point.cast", "time.point.special", "time.traits.specializations"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std;
using namespace std::chrono;
struct Clock {};
using P = time_point<Clock, minutes>;
using Q = time_point<Clock, seconds>;
static_assert(is_same_v<common_type_t<P, Q>, Q>);
static_assert(is_convertible_v<P, Q> && !is_convertible_v<Q, P>);
static_assert(Q::min().time_since_epoch() == seconds::min());
static_assert(Q::max().time_since_epoch() == seconds::max());
constexpr int test() {
  Q t = P(minutes(2));
  if ((t++).time_since_epoch() != 120s || (++t).time_since_epoch() != 122s)
    return 1;
  t -= minutes(1);
  if ((--t).time_since_epoch() != 61s || (t--).time_since_epoch() != 61s)
    return 2;
  t += seconds(4);
  auto v = t - 22001ms;
  if (floor<seconds>(v) != Q(41s) || ceil<seconds>(v) != Q(42s) ||
      time_point_cast<seconds>(v) != Q(41s))
    return 3;
  return round<seconds>(v).time_since_epoch().count();
}
static_assert(test() == 42);
int main() { return test(); }
