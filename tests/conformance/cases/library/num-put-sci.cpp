/* cf-test
purpose = "Use the stream precision for a scientific exponent conversion."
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
  s.setf(s.scientific, s.floatfield);
  s.precision(3);
  auto &f = std::use_facet<std::num_put<char>>(s.getloc());
  auto last = f.put(std::ostreambuf_iterator<char>(&b), s, '_', 42.0);
  return !last.failed() && s.width() == 0 && std::string(b.data) == "4.200e+01"
             ? 42
             : 0;
}
