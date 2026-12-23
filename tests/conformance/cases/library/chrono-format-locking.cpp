/* cf-test
purpose = "The locking trait follows the representation of durations and the clock and zone types."
clauses = ["time.format", "time.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

static_assert(std::enable_nonlocking_formatter_optimization<nanoseconds>);
static_assert(std::enable_nonlocking_formatter_optimization<zoned_seconds>);
static_assert(std::enable_nonlocking_formatter_optimization<local_seconds>);
static_assert(std::enable_nonlocking_formatter_optimization<year_month_day>);
static_assert(std::enable_nonlocking_formatter_optimization<hh_mm_ss<seconds>>);
static_assert(!std::formattable<steady_clock::time_point, char>);
int main() { return 42; }
