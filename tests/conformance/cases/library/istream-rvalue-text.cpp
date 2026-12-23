/* cf-test
purpose = "Forward an rvalue stream to the string extraction overload."
clauses = ["istream.rvalue","string.io"]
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
  std::string x;
  auto &&r = std::move(s) >> x;
  return &r == &s && x == "42" ? 42 : 1;
}
