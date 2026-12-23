/* cf-test
purpose = "Extract a signed integer after leading spaces."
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
  char data[] = " 42x";
  Source b(data);
  std::istream s(&b);
  int n = 0;
  s >> n;
  return s.good() && s.peek() == 'x' ? n : 0;
}
