/* cf-test
purpose = "Fail and leave a leading delimiter in place for get."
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
int main() {
  char data[] = "\nabc";
  Source b(data);
  std::istream s(&b);
  char out[3] = {'*'};
  s.get(out, 3);
  return s.fail() && s.gcount() == 0 && !out[0] && b.sgetc() == '\n' ? 42 : 1;
}
