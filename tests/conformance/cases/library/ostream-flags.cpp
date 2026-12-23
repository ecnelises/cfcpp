/* cf-test
purpose = "Combine masked flag changes with explicit base selection."
clauses = ["std.manip"]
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
  os << std::setiosflags(std::ios::showbase | std::ios::uppercase)
     << std::setbase(16) << 42 << std::resetiosflags(std::ios::showbase) << 42
     << std::setbase(10) << 42;
  return os.good() && std::string(b.data) == "0X2A2A42" ? 42 : 0;
}
