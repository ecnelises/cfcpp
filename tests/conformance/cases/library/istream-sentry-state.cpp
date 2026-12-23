/* cf-test
purpose = "Add failbit when entering sentry with a non-good state."
clauses = ["istream.sentry"]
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
  char data[] = "X";
  Source b(data);
  std::istream s(&b);
  s.setstate(s.eofbit);
  std::istream::sentry guard(s);
  return !guard && s.eof() && s.fail() && b.sgetc() == 'X' ? 42 : 0;
}
