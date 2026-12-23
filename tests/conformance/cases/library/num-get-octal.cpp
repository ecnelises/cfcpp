/* cf-test
purpose = "Detect octal and stop before the first out-of-radix digit."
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
  char data[] = "0529";
  Source b(data);
  std::ios s(&b);
  s.unsetf(s.basefield);
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  unsigned int n = 0;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
  return st == s.goodbit && n == 42 && it != std::istreambuf_iterator<char>() &&
                 *it == '9'
             ? 42
             : 0;
}
