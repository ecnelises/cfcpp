/* cf-test
purpose = "Fail before numeric conversion if skipping reaches the end."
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
  char data[] = "   \t";
  Source b(data);
  std::istream s(&b);
  int value = 42;
  s >> value;
  return s.eof() && s.fail() && !s.bad() ? value : 1;
}
