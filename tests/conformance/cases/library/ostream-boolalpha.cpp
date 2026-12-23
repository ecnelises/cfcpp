/* cf-test
purpose = "Switch between alphabetic and numeric boolean insertion."
clauses = ["fmtflags.manip"]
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
  os << std::boolalpha << true << ' ' << false << std::noboolalpha << true;
  return os.good() && std::string(b.data) == "true false1" ? 42 : 0;
}
