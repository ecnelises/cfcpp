/* cf-test
purpose = "Combine and compare different tick periods and round negative counts."
clauses = ["time.duration.nonmember", "time.duration.comparisons", "time.duration.cast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std;
using namespace chrono;
static_assert((minutes(2) + seconds(3)).count() == 123);
static_assert(seconds(120) == minutes(2));
static_assert(seconds(119) < minutes(2));
static_assert(1.5 * minutes(2) == seconds(180));
static_assert((minutes(2) / seconds(20)) == 6);
static_assert(minutes(2) % seconds(7) == seconds(1));
static_assert(round<seconds>(milliseconds(-2500)).count() == -2);
static_assert(floor<seconds>(milliseconds(-2500)).count() == -3);
static_assert(ceil<seconds>(milliseconds(-2100)).count() == -2);
int main() {
  auto v = minutes(1) - seconds(18);
  return v.count();
}
