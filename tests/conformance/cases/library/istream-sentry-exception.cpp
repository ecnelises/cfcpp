/* cf-test
purpose = "Set badbit on an exception during whitespace skipping."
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
struct Input : std::streambuf {
  int_type underflow() override { throw 42; }
};
int main() {
  Input b;
  std::istream s(&b);
  int x = 1;
  s >> x;
  return s.bad() && x == 1 ? 42 : 0;
}
