/* cf-test
purpose = "Extract characters and terminate a bounded array."
clauses = ["istream.extractors"]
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
  char data[] = "ab cd";
  Source b(data);
  std::istream s(&b);
  char first = 0, second[3]{};
  s >> first >> second;
  return first == 'a' && std::string(second) == "b" && s.get() == ' ' ? 42 : 1;
}
