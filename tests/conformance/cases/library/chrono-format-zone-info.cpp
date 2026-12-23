/* cf-test
purpose = "An unambiguous transition has a known UTC displacement and abbreviation."
clauses = ["time.format", "time.zone.info.sys", "time.zone.info.local"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto z = locate_zone("Asia/Kathmandu");
  auto t = sys_days(2020y / 1 / 1);
  auto i = z->get_info(t);
  auto local = z->get_info(z->to_local(t));
  return std::format("{:%z %Z} {:%Ez}", i, local) == "+0545 +0545 +05:45" ? 42
                                                                          : 1;
}
