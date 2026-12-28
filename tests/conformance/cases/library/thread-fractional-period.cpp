/* cf-test
purpose = "Handle floating-point waits when the period and nanoseconds have no representable common denominator."
clauses = ["thread.thread.this", "thread.req.timing"]
hosted = true
mode = "run"
result = 42
*/
#include <chrono>
#include <thread>
using namespace std::chrono;
int main() {
  using Tiny = duration<double, std::ratio<1, 9223372036854775783LL>>;
  std::this_thread::sleep_until(time_point<steady_clock, Tiny>(Tiny(-1.5)));
  auto before = steady_clock::now();
  std::this_thread::sleep_for(Tiny(2.4e14));
  return steady_clock::now() - before >= microseconds(25) ? 42 : 1;
}
