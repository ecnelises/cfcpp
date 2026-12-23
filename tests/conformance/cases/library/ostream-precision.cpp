/* cf-test
purpose = "Carry a precision setting across fixed and scientific fields."
clauses = ["floatfield.manip","std.manip"]
mode = "run"
result = 42
hosted = true
*/
#include <ostream>
#include <string>
struct B : std::streambuf {
  char data[120]{};
  B() { setp(data, data + 119); }
};
#include <iomanip>
#include <bitset>
#include <iterator>
#include <string_view>
int main() {
  B b;
  std::ostream os(&b);
  os << std::fixed << std::setprecision(2) << 42.125 << ' ' << std::scientific
     << 42.0;
  return os.good() && std::string(b.data) == "42.12 4.20e+01" ? 42 : 0;
}
