/* cf-test
purpose = "Restore formatting flags at an unterminated quoted field."
clauses = ["quoted.manip"]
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
  char data[] = "\"foo\\";
  Source b(data);
  std::istream s(&b);
  std::string text;
  s >> std::quoted(text);
  return text == "foo" && (s.flags() & s.skipws) && s.fail() && s.eof() ? 42
                                                                        : 1;
}
