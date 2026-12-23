/* cf-test
purpose = "Transfer initial whitespace and retain the rejected character."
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
struct D : std::streambuf {
  char dest[2];
  D() { setp(dest, dest + 2); }
};
int main() {
  char data[] = " ab";
  Source b(data);
  std::istream s(&b);
  D d;
  s >> &d;
  return s.good() && d.dest[0] == ' ' && d.dest[1] == 'a' && b.sgetc() == 'b'
             ? 42
             : 1;
}
