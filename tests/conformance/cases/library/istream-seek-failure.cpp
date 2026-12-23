/* cf-test
purpose = "Keep the last count when a seek fails."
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
  s.seekg(1, std::ios::cur);
  return s.fail() && s.gcount() == 1 ? 42 : 1;
}
