/* cf-test
purpose = "Use the stream decimal point when writing fractional seconds."
clauses = ["time.hms.nonmembers", "time.clock.system.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

#include <locale>
struct Comma : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
};
int main() {
  std::ostringstream o;
  o.imbue(std::locale(std::locale::classic(), new Comma));
  o << hh_mm_ss{1ms} << ' ' << sys_time<microseconds>{-1us};
  return o.str() == "00:00:00,001 1969-12-31 23:59:59,999999" ? 42 : 1;
}
