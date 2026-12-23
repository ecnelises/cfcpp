/* cf-test
purpose = "Parse mixed-case wide names and a modified offset with a wide string format."
clauses = ["time.parse", "time.clock.system.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;
int main() {
  std::wistringstream s(L"maRcH/2/2020 05:30:19.123 +05:30 IST");
  sys_time<milliseconds> t;
  std::wstring zone;
  minutes offset;
  s >> parse(std::wstring(L"%h/%e/%Y %T %Oz %Z"), t, zone, offset);
  if (!s || !s.eof() || zone != L"IST" || offset != minutes(330))
    return 1;
  return t == sys_days{year(2020) / 3 / 2} + milliseconds(19123) ? 42 : 2;
}
