/* cf-test
purpose = "Decode escaped delimiters with whitespace and restore skipws."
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
  char data[] = " \t\"a b\\\"c\"!";
  Source b(data);
  std::istream s(&b);
  std::string text;
  s >> std::quoted(text);
  return text == "a b\"c" && (s.flags() & s.skipws) && s.get() == '!' ? 42 : 1;
}
