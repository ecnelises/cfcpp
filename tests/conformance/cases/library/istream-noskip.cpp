/* cf-test
purpose = "Preserve whitespace after disabling skipws."
clauses = ["istream.extractors"]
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
int main() {
  char data[] = " \tx";
  Source b(data);
  std::istream s(&b);
  char c;
  s >> std::noskipws >> c;
  return c == ' ' && s.get() == '\t' ? 42 : 1;
}
