/* cf-test
purpose = "Consume trailing whitespace without changing gcount or setting failbit."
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
int main() {
  char data[] = "X  \t";
  Source b(data);
  std::istream s(&b);
  s.get();
  s >> std::ws;
  return s.gcount() == 1 && s.eof() && !s.fail() ? 42 : 1;
}
