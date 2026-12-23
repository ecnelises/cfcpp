/* cf-test
purpose = "Return the input stream after extracting from an xvalue."
clauses = ["istream.rvalue"]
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
  char data[] = " 42";
  Source b(data);
  std::istream s(&b);
  int i = 0;
  auto &&r = std::move(s) >> i;
  return &r == &s ? i : 0;
}
