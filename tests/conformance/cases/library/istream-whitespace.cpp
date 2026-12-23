/* cf-test
purpose = "Skip spaces with the ws manipulator."
clauses = ["istream.manip"]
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
  char data[] = " \t\nx";
  Source b(data);
  std::istream s(&b);
  s >> std::ws;
  return s.get() == 'x' ? 42 : 1;
}
