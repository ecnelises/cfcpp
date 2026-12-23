/* cf-test
purpose = "Dispatch integer insertion through an imbued num_put facet."
clauses = ["ostream.inserters.arithmetic"]
mode = "run"
result = 42
hosted = true
*/
#include <ostream>
#include <string>
struct B : std::streambuf {
  char data[120]{};
  B() { setp(data, data + 119); }
};
#include <iomanip>
#include <bitset>
#include <iterator>
#include <string_view>
#include <locale>
struct P : std::num_put<char> {
  iter_type do_put(iter_type out, std::ios_base &, char,
                   long n) const override {
    *out++ = 'x';
    *out++ = char(n);
    return out;
  }
};
int main() {
  B b;
  std::ostream s(&b);
  s.imbue(std::locale(std::locale::classic(), new P));
  s << 42;
  return std::string(b.data) == "x*" ? 42 : 0;
}
