/* cf-test
purpose = "Pad a hexadecimal field after the uppercase radix prefix."
clauses = ["std.manip","basefield.manip"]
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
  os << std::showbase << std::uppercase << std::hex << std::setw(9)
     << std::setfill('_') << std::internal << 42;
  return os.good() && std::string(b.data) == "0X_____2A" ? 42 : 0;
}
