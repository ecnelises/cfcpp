/* cf-test
purpose = "Honor alternate delimiters and escapes when quoting a string."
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
  std::string s = "x$';";
  os << std::quoted(s, '\'', '$');
  return os.good() && std::string(b.data) == "'x$$$';'" ? 42 : 0;
}
