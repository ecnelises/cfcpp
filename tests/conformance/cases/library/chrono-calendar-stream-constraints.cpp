/* cf-test
purpose = "Check sub-day output constraints for local and system time points."
clauses = ["time.clock.local", "time.clock.system.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

template <class T>
concept Writable = requires(std::ostream &s, T t) { s << t; };
static_assert(Writable<sys_days> && Writable<local_seconds>);
static_assert(!Writable<sys_time<duration<double>>>);
static_assert(!Writable<local_time<duration<float>>>);
int main() { return 42; }
