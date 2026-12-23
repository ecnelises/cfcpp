/* cf-test
purpose = "Count the transferred part of a short block read."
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
  char data[] = "a\tb";
  Source b(data);
  std::istream s(&b);
  char x[8]{};
  s.read(x, 7);
  return s.gcount() == 3 && s.fail() && s.eof() && x[2] == 'b' ? 42 : 1;
}
