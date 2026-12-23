/* cf-test
purpose = "Validate clock traits, exception specifications and conversions across the Unix epoch."
clauses = ["time.clock.req", "time.clock.system.members", "time.clock.file.members", "time.clock.hires", "time.traits.is.clock"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
static_assert(is_clock_v<steady_clock>);
static_assert(is_clock_v<high_resolution_clock>);
static_assert(is_clock_v<system_clock> && is_clock_v<file_clock>);
static_assert(steady_clock::is_steady && !system_clock::is_steady);
static_assert(!is_clock_v<local_t>);
static_assert(noexcept(system_clock::now()) && noexcept(steady_clock::now()));
static_assert(std::is_same_v<sys_seconds, time_point<system_clock, seconds>>);
int main() {
  auto old = system_clock::from_time_t(-1);
  auto f = file_clock::from_sys(old);
  auto t = file_clock::to_sys(f);
  return old == t && system_clock::to_time_t(t) == -1 &&
                 old.time_since_epoch() == -1s
             ? 42
             : 1;
}
