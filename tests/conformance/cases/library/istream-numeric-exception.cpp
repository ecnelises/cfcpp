/* cf-test
purpose = "Assign the numeric destination before reporting a failed conversion."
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
  char data[] = "abc";
  Source b(data);
  std::istream s(&b);
  int n = 42;
  s.exceptions(s.failbit);
  try {
    s >> n;
  } catch (const std::ios_base::failure &) {
    return !n && s.fail() && !s.bad() ? 42 : 1;
  }
  return 2;
}
