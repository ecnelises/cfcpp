/* cf-test
purpose = "Reinsert a matching character and reset gcount."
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
  s.putback('a');
  return s.good() && s.gcount() == 0 && s.get() == 'a' ? 42 : 1;
}
