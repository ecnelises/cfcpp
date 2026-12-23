/* cf-test
purpose = "Terminate the destination even if sentry rejects the operation."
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
  s.setstate(s.failbit);
  char x = '*';
  s.getline(&x, 1);
  return s.fail() && !x && s.gcount() == 0 ? 42 : 1;
}
