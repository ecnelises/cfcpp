/* cf-test
purpose = "Retain trailing zeros in general notation when showpoint is set."
clauses = ["facet.num.put.virtuals"]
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
  os << std::showpoint << std::setprecision(4) << 42.0 << ' '
     << std::noshowpoint << 42.0;
  return os.good() && std::string(b.data) == "42.00 42" ? 42 : 0;
}
