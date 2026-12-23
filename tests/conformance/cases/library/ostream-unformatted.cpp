/* cf-test
purpose = "Unformatted character and array output preserve the next width."
clauses = ["ostream.unformatted"]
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
  os << std::setw(4);
  os.put('x');
  os.write("tz", 2);
  os << 1;
  return os.good() && std::string(b.data) == "xtz   1" ? 42 : 0;
}
