/* cf-test
purpose = "Read hexadecimal, named bool and floating fields in succession."
clauses = ["istream.formatted.arithmetic"]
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
  char data[] = " 2a true 4.25";
  Source b(data);
  std::istream s(&b);
  int i;
  bool flag;
  float f;
  s >> std::hex >> i >> std::boolalpha >> flag >> f;
  return s.eof() && !s.fail() && flag && f == 4.25 ? i : 0;
}
