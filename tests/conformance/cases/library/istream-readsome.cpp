/* cf-test
purpose = "Return only the readily available characters."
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
  char data[] = "x y";
  Source b(data);
  std::istream s(&b);
  char out[4]{};
  auto n = s.readsome(out, 4);
  return n == 3 && s.gcount() == 3 && s.good() && std::string(out) == "x y" ? 42
                                                                            : 2;
}
