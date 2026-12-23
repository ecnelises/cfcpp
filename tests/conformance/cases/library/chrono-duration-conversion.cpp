/* cf-test
purpose = "Allow integral exact conversion and require an explicit cast to truncate ticks."
clauses = ["time.duration.cons", "time.duration.cast", "time.duration.observer", "time.traits.specializations"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std;
using namespace chrono;
static_assert(is_convertible_v<minutes, seconds>);
static_assert(!is_convertible_v<seconds, minutes>);
static_assert(!is_constructible_v<seconds, double>);
static_assert(is_same_v<common_type_t<minutes, seconds>, seconds>);
static_assert(duration_cast<seconds>(milliseconds{42500}).count() == 42);
constexpr seconds s = minutes(2);
static_assert(s.count() == 120);
int main() { return duration_cast<seconds>(milliseconds(42123)).count(); }
