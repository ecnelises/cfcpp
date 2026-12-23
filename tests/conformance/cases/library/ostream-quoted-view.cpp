/* cf-test
purpose = "Quote a substring view and pad the entire delimited field."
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
  std::string_view v = "42xyz";
  os << std::setfill('_') << std::setw(7) << std::quoted(v.substr(0, 2));
  return os.good() && std::string(b.data) == "___\"42\"" ? 42 : 0;
}
