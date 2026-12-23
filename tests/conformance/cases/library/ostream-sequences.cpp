/* cf-test
purpose = "Consume a field width once each for strings, views and bitsets."
clauses = ["ostream.inserters.character"]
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
  std::string message = "hi";
  os << std::setw(4) << message << std::setw(4) << std::string_view("ok")
     << std::setw(5) << std::bitset<3>(5);
  return os.good() && std::string(b.data) == "  hi  ok  101" ? 42 : 0;
}
