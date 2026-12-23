/* cf-test
purpose = "Clamp a positive double overflow and record failure."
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
  char data[] = "1e+9999";
  Source b(data);
  std::ios s(&b);
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  double n = 0;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
  return n == std::numeric_limits<double>::max() && st == (s.eofbit | s.failbit)
             ? 42
             : 0;
}
