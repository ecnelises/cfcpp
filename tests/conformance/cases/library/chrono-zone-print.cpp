/* cf-test
purpose = "Expose zone information in both stream character widths."
clauses = ["time.zone.info.sys", "time.zone.info.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {
  auto z = locate_zone("UTC");
  std::ostringstream a;
  std::wostringstream b;
  a << z->get_info(sys_seconds{});
  b << z->get_info(local_seconds{});
  return !a.str().empty() && !b.str().empty() ? 42 : 1;
}
