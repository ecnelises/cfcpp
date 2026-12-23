/* cf-test
purpose = "Use hexadecimal floating notation independently of requested precision."
clauses = ["floatfield.manip","facet.num.put.virtuals"]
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
  os << std::hexfloat << std::setprecision(0) << 42.0 << ' '
     << std::defaultfloat << std::setprecision(4) << 42.0;
  return os.good() && std::string(b.data) == "0x1.5p+5 42" ? 42 : 0;
}
