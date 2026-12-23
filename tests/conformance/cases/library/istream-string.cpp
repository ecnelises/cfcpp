/* cf-test
purpose = "Leave the whitespace after an extracted string."
clauses = ["string.io"]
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
  char data[] = " 12 abc";
  Source b(data);
  std::istream s(&b);
  std::string word;
  s >> word;
  return word == "12" && s.peek() == ' ' ? 42 : 1;
}
