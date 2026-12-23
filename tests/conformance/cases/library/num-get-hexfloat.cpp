/* cf-test
purpose = "Parse the hexadecimal floating field in the Stage 2 example."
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
  char data[] = "0x1a.bp+07p";
  Source b(data);
  std::ios s(&b);
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  double n = 0;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
#if __cplusplus >= 202302L
  constexpr double expected = 3416;
#else
  constexpr double expected = 26.6875;
#endif
  return st == s.goodbit && n == expected &&
                 it != std::istreambuf_iterator<char>() && *it == 'p'
             ? 42
             : 0;
}
