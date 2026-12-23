/* cf-test
purpose = "Set badbit on a rejected replacement character."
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
  char data[] = "abc";
  Source b(data);
  std::istream s(&b);
  s.get();
  s.putback('b');
  return s.bad() && s.gcount() == 0 && b.sgetc() == 'b' ? 42 : 1;
}
