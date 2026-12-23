/* cf-test
purpose = "Apply a field width once to string input."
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
  char data[] = "  abcde";
  Source b(data);
  std::istream s(&b);
  std::string word;
  s >> std::setw(3) >> word;
  return word == "abc" && s.width() == 0 && s.get() == 'd' ? 42 : 1;
}
