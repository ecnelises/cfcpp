/* cf-test
purpose = "Use the decimal point and separator from the numeric facet."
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
struct P : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
  char do_thousands_sep() const override { return '.'; }
  std::string do_grouping() const override { return "\3"; }
};
int main() {
  char data[] = "1.042,50!";
  Source b(data);
  std::ios s(&b);
  s.imbue(std::locale(s.getloc(), new P));
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  double n = 0;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
  return st == s.goodbit && n == 1042.5 &&
                 it != std::istreambuf_iterator<char>() && *it == '!'
             ? 42
             : 0;
}
