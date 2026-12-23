/* cf-test
purpose = "Use both integral and fractional duration suffixes."
clauses = ["time.duration.literals", "time.duration.cast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono_literals;
static_assert(1h == 60min);
static_assert(2.5s == 2500ms);
static_assert(1.25h == 75min);
int main() {
  return std::chrono::duration_cast<std::chrono::seconds>(1min - 18s).count();
}
