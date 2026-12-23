/* cf-test
purpose = "Extract an unquoted field without dropping the first character."
clauses = ["quoted.manip"]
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
  char data[] = "plain text";
  Source b(data);
  std::istream s(&b);
  std::string t;
  s >> std::quoted(t);
  return t == "plain" && s.peek() == ' ' ? 42 : 1;
}
