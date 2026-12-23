/* cf-test
purpose = "Treat an immediate delimiter as a successful extraction."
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
  char data[] = "!x";
  Source b(data);
  std::istream s(&b);
  std::string text = "old";
  std::getline(s, text, '!');
  return text.empty() && s.good() && s.get() == 'x' ? 42 : 1;
}
