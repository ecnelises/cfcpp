/* cf-test
purpose = "Use the matching unsigned width before formatting negative short and int values."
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
  os << std::hex << static_cast<short>(-1) << ' ' << -1 << ' ' << 42;
  return os.good() && std::string(b.data) == "ffff ffffffff 2a" ? 42 : 0;
}
