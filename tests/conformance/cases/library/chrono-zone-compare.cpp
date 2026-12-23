/* cf-test
purpose = "Compare full-width signed ticks across periods and preserve unsigned conversion."
clauses = ["time.duration.comparisons", "time.point.comparisons"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
static_assert(sys_seconds::min() < sys_time<nanoseconds>::min());
static_assert(seconds::max() > milliseconds::max());
static_assert((seconds::min() <=> milliseconds::min()) < 0);
static_assert((days::max() <=> seconds::max()) > 0);
static_assert(!(seconds::min() == milliseconds::zero()));
using A = duration<long long, std::ratio<2>>;
using B = duration<long long, std::ratio<3>>;
static_assert(A(9000000000000000000LL) == B(6000000000000000000LL));
static_assert(A(-9000000000000000000LL) < B(-5999999999999999999LL));
using U = duration<unsigned long long>;
static_assert(U::max() == seconds(-1));
int main() { return days::min() < seconds::min() ? 42 : 1; }
