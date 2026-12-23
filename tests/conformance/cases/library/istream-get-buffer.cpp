/* cf-test
purpose = "Transfer to another stream buffer up to a delimiter."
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
struct D : std::streambuf {
  char dest[2];
  D() { setp(dest, dest + 2); }
};
int main() {
  char data[] = "abc";
  Source b(data);
  std::istream s(&b);
  D d;
  s.get(d, 'c');
  return s.good() && s.gcount() == 2 && d.dest[0] == 'a' && b.sgetc() == 'c'
             ? 42
             : 1;
}
