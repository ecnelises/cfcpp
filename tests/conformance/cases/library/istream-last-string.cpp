/* cf-test
purpose = "Allow a final unterminated nonempty line."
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
  char data[] = "42";
  Source b(data);
  std::istream s(&b);
  std::string word;
  std::getline(s, word);
  return word == "42" && s.eof() && !s.fail() ? 42 : 1;
}
