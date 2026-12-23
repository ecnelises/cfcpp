/* cf-test
purpose = "Apply width once to each left- and right-aligned character sequence."
clauses = ["ostream.inserters.character","std.manip"]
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
  os << std::setfill('.') << std::left << std::setw(5) << "ab" << std::right
     << std::setw(4) << 'X' << 'Z';
  return os.good() && std::string(b.data) == "ab......XZ" ? 42 : 0;
}
