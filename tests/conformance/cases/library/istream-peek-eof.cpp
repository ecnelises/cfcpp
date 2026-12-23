/* cf-test
purpose = "Set eofbit alone on peeking at an empty buffer."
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
  char data[] = "";
  Source b(data);
  std::istream s(&b);
  return s.peek() == std::char_traits<char>::eof() && s.eof() && !s.fail() &&
                 s.gcount() == 0
             ? 42
             : 1;
}
