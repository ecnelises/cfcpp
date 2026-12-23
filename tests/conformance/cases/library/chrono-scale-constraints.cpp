/* cf-test
purpose = "Exclude clock conversions without a route and keep identity conversions."
clauses = ["time.clock.cast.fn", "time.clock.cast.id"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
template <class To, class From>
concept Has = requires(time_point<From, milliseconds> p) { clock_cast<To>(p); };
static_assert(!Has<system_clock, steady_clock>);
static_assert(!Has<steady_clock, system_clock>);
static_assert(!Has<file_clock, steady_clock>);
static_assert(Has<steady_clock, steady_clock>);
static_assert(Has<file_clock, tai_clock>);
int main() { return 42; }
