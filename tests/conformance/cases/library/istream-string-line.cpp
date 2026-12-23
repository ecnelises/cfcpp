/* cf-test
purpose = "Keep gcount from the previous input during string getline."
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
  char data[] = "xy\nabc";
  Source b(data);
  std::istream s(&b);
  std::string word;
  s.get();
  std::getline(s, word);
  return word == "y" && s.gcount() == 1 && s.get() == 'a' ? 42 : 1;
}
