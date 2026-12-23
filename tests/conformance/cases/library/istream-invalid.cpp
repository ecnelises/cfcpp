/* cf-test
purpose = "Store zero on conversion failure after a successful sentry."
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
int main() {
  char data[] = "!";
  Source b(data);
  std::istream s(&b);
  int n = 42;
  s >> n;
  return !n && s.fail() && b.sgetc() == '!' ? 42 : 1;
}
