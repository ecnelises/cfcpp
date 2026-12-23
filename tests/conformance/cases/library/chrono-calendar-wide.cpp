/* cf-test
purpose = "Apply outer width to a complete wide date and retain the time precision."
clauses = ["time.cal.ymd.nonmembers", "time.hms.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::wostringstream o;
  o.fill(L'_');
  o.width(13);
  o << 2024y / 2 / 29 << L' ' << hh_mm_ss{123ms};
  return o.str() == L"___2024-02-29 00:00:00.123" ? 42 : 1;
}
