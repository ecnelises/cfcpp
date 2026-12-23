/* cf-test
purpose = "Round a halfway fixed decimal in the default rounding mode."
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
int main() {
  B b;
  std::ios s(&b);
  s.setf(s.fixed, s.floatfield);
  s.precision(2);
  auto &f = std::use_facet<std::num_put<char>>(s.getloc());
  auto last = f.put(std::ostreambuf_iterator<char>(&b), s, '_', -42.125);
  return !last.failed() && s.width() == 0 && std::string(b.data) == "-42.12"
             ? 42
             : 0;
}
