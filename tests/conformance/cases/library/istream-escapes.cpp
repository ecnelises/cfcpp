/* cf-test
purpose = "Respect user-selected quote and escape characters."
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
  char data[] = " |abc~| d|";
  Source b(data);
  std::istream s(&b);
  std::string t;
  s >> std::quoted(t, '|', '~');
  return t == "abc| d" && s.good() ? 42 : 1;
}
