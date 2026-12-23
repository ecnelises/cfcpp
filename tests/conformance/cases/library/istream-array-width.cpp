/* cf-test
purpose = "Bound character extraction by storage even with a larger width."
clauses = ["istream.extractors"]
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
  char data[] = "abcde";
  Source b(data);
  std::istream s(&b);
  char x[4];
  s >> std::setw(7) >> x;
  return std::string(x) == "abc" && s.width() == 0 && s.get() == 'd' ? 42 : 1;
}
