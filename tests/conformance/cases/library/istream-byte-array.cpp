/* cf-test
purpose = "Read narrow byte arrays and signed characters."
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
  char data[] = "abcde";
  Source b(data);
  std::istream s(&b);
  unsigned char x[3];
  signed char y = 0;
  s >> x >> y;
  return x[0] == 'a' && x[1] == 'b' && !x[2] && y == 'c' ? 42 : 1;
}
