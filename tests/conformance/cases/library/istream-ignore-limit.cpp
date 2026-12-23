/* cf-test
purpose = "Ignore through a delimiter with the size limit disabled."
clauses = ["istream.unformatted"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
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
  char data[] = "abc!z";
  Source b(data);
  std::istream s(&b);
  s.ignore(std::numeric_limits<std::streamsize>::max(), '!');
  return s.gcount() == 4 && s.get() == 'z' ? 42 : 1;
}
