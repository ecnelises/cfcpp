/* cf-test
purpose = "Clamp a signed short and report both eofbit and failbit."
clauses = ["istream.formatted.arithmetic"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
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
int main() {
  char data[] = "99999";
  Source b(data);
  std::istream s(&b);
  short n = 0;
  s >> n;
  return s.eof() && s.fail() && n == std::numeric_limits<short>::max() ? 42 : 0;
}
