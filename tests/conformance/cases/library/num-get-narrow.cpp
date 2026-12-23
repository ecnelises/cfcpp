/* cf-test
purpose = "Check the actual destination range of unsigned short."
clauses = ["facet.num.get.virtuals"]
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
#include <limits>

int main() {
  char data[] = "65536";
  Source b(data);
  std::ios s(&b);
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  unsigned short n = 0;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
  return st == (s.eofbit | s.failbit) && n == 65535 ? 42 : 0;
}
