/* cf-test
purpose = "Show an explicit plus sign only for signed decimal integers."
clauses = ["ostream.inserters.arithmetic"]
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
  os << std::showpos << 42 << ' ' << 42U << ' ' << std::noshowpos << 0;
  return os.good() && std::string(b.data) == "+42 42 0" ? 42 : 0;
}
