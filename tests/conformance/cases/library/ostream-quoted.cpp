/* cf-test
purpose = "Escape both a quotation mark and the escape character."
clauses = ["quoted.manip"]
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
  os << std::quoted("x\" y\\z");
  return os.good() && std::string(b.data) == "\"x\\\" y\\\\z\"" ? 42 : 0;
}
