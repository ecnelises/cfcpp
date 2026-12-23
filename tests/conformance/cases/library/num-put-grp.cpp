/* cf-test
purpose = "Repeat the last nonzero grouping width to the left."
clauses = ["facet.num.put.members","facet.num.put.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <ios>
#include <iterator>
#include <streambuf>
#include <string>
struct B : std::streambuf {
  char data[120]{};
  B() { setp(data, data + 119); }
};
struct P : std::numpunct<char> {
  std::string do_grouping() const override { return "\3\2"; }
  char do_thousands_sep() const override { return '_'; }
  char do_decimal_point() const override { return ','; }
};
int main() {
  B b;
  std::ios s(&b);
  s.imbue(std::locale(s.getloc(), new P));
  auto &f = std::use_facet<std::num_put<char>>(s.getloc());
  auto last = f.put(std::ostreambuf_iterator<char>(&b), s, '_', 123456789L);
  return !last.failed() && s.width() == 0 &&
                 std::string(b.data) == "12_34_56_789"
             ? 42
             : 0;
}
