/* cf-test
purpose = "Preserve gcount across synchronization."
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
  return s.sync() == 0 && s.gcount() == 1 && b.sgetc() == 'b' ? 42 : 1;
}
