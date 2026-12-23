/* cf-test
purpose = "Apply an ios manipulator before formatting a field."
clauses = ["ostream.inserters"]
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
#include <locale>
std::ios &custom(std::ios &s) {
  s.width(4);
  return s;
}
int main() {
  B b;
  std::ostream os(&b);
  os << custom << 42;
  return std::string(b.data) == "  42" ? 42 : 1;
}
