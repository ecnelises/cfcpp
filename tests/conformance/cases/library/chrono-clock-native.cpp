/* cf-test
purpose = "Read wall, file and steady clocks and check ordering across calls."
clauses = ["time.clock.steady", "time.clock.system.members", "time.clock.file.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
int main() {
  auto a = steady_clock::now();
  auto b = system_clock::now();
  auto c = file_clock::now();
  auto d = steady_clock::now();
  return a <= d && system_clock::to_time_t(b) > 1000000000 &&
                 file_clock::to_sys(c).time_since_epoch() > 1s
             ? 42
             : 1;
}
