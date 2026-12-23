/* cf-test
purpose = "Leave the delimiter after filling a get buffer."
clauses = ["istream.unformatted"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <ios>
#include <iterator>
#include <streambuf>
#include <string>
struct Source : std::streambuf {
  explicit Source(char *s) {
    setg(s, s, s + std::char_traits<char>::length(s));
  }
};
#include <istream>
#include <iomanip>
#include <bitset>
int main() {
  char data[] = "42\nz";
  Source b(data);
  std::istream s(&b);
  char x[3]{};
  s.get(x, 3);
  return s.good() && s.gcount() == 2 && x[1] == '2' && s.get() == '\n' ? 42 : 1;
}
