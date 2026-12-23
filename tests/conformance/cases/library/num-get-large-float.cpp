/* cf-test
purpose = "Preserve the sign while saturating a float overflow."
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
  char data[] = "-1e50";
  Source b(data);
  std::ios s(&b);
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  float n = 0;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
  return n == -std::numeric_limits<float>::max() && st == (s.eofbit | s.failbit)
             ? 42
             : 0;
}
