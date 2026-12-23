/* cf-test
purpose = "Clear eofbit and restore the last extracted character."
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
#include <bitset>
int main() {
  char data[] = "xy";
  Source b(data);
  std::istream s(&b);
  s.ignore(std::numeric_limits<std::streamsize>::max());
  s.unget();
  return s.good() && s.gcount() == 0 && s.get() == 'y' ? 42 : 1;
}
