/* cf-test
purpose = "Preserve a floating fraction across a non-hour offset."
clauses = ["time.zone.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("Asia/Kathmandu");
  using D = duration<double>;
  sys_time<D> sys{D(1704000000.25)};
  auto t = z->to_local(sys);
  if (t.time_since_epoch() != sys.time_since_epoch() + 5h + 45min)
    return 1;
  return z->to_sys(t) == sys ? 42 : 2;
}
