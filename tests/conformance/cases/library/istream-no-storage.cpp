/* cf-test
purpose = "Leave a zero-length destination alone."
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
  char data[] = "x";
  Source b(data);
  std::istream s(&b);
  char x = '*';
  s.get(&x, 0);
  return s.fail() && s.gcount() == 0 && x == '*' && b.sgetc() == 'x' ? 42 : 1;
}
