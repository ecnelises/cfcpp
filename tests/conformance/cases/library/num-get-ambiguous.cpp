/* cf-test
purpose = "Leave the mismatching character in a partially matched bool name."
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
struct Pair : std::numpunct<char> {
  std::string do_truename() const override { return "a"; }
  std::string do_falsename() const override { return "abb"; }
};
int main() {
  char data[] = "abc";
  Source b(data);
  std::ios s(&b);
  s.imbue(std::locale(s.getloc(), new Pair));
  s.setf(s.boolalpha);
  auto &f = std::use_facet<std::num_get<char>>(s.getloc());
  std::ios_base::iostate st = std::ios::goodbit;
  bool n = true;
  auto it = f.get(std::istreambuf_iterator<char>(&b),
                  std::istreambuf_iterator<char>(), s, st, n);
  return st == s.failbit && !n && it != std::istreambuf_iterator<char>() &&
                 *it == 'c'
             ? 42
             : 0;
}
