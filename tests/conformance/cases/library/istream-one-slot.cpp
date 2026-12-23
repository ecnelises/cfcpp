/* cf-test
purpose = "Allow a one-element buffer for an empty line."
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
  char data[] = "\nx";
  Source b(data);
  std::istream s(&b);
  char out[1] = {'*'};
  s.getline(out, 1);
  return s.good() && s.gcount() == 1 && !out[0] && b.sgetc() == 'x' ? 42 : 1;
}
