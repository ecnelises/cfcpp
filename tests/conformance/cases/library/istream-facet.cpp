/* cf-test
purpose = "Delegate integer input to the imbued num_get facet."
clauses = ["istream.formatted.arithmetic"]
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
struct F : std::num_get<char> {
  iter_type do_get(iter_type in, iter_type, std::ios_base &,
                   std::ios_base::iostate &state, long &x) const override {
    x = 42;
    state = std::ios::goodbit;
    return ++in;
  }
};
int main() {
  char data[] = "xy";
  Source b(data);
  std::istream s(&b);
  s.imbue(std::locale(s.getloc(), new F));
  int x = 0;
  s >> x;
  return s.good() && s.peek() == 'y' ? x : 1;
}
