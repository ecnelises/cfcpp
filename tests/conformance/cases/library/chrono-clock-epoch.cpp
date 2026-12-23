/* cf-test
purpose = "Use truncation toward the epoch in system clock conversions."
clauses = ["time.clock.system.members", "ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <ctime>
using namespace std::chrono;
int main() {
  auto a = system_clock::from_time_t(std::time_t(-2));
  if (system_clock::to_time_t(a + 1ms) != -1 ||
      system_clock::to_time_t(a - 1ms) != -2)
    return 1;
  auto p = system_clock::from_time_t(41);
  auto q = file_clock::from_sys(p + 1999ms);
  return system_clock::to_time_t(file_clock::to_sys(q));
}
