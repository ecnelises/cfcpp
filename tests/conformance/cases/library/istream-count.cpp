/* cf-test
purpose = "Reset the unformatted count during lookahead."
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
#include <bitset>
int main() {
  char data[] = "abc";
  Source b(data);
  std::istream s(&b);
  s.get();
  s.unget();
  s.ignore(2);
  return s.gcount() == 2 && s.peek() == 'c' && s.gcount() == 0 ? 42 : 1;
}
