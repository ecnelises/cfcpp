/* cf-test
purpose = "Stop with failbit and a terminator when a line does not fit."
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
  char data[] = "xyz\n";
  Source b(data);
  std::istream s(&b);
  char x[3];
  s.getline(x, 3);
  return s.fail() && s.gcount() == 2 && std::string(x) == "xy" &&
                 b.sgetc() == 'z'
             ? 42
             : 1;
}
