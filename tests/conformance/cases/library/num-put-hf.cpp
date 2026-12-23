/* cf-test
purpose = "Use exact hexadecimal floating output independent of the stream precision."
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
  s.setf(s.floatfield);
  s.precision(1);
  auto &f = std::use_facet<std::num_put<char>>(s.getloc());
  auto last = f.put(std::ostreambuf_iterator<char>(&b), s, '_', 42.0);
  return !last.failed() && s.width() == 0 && std::string(b.data) == "0x1.5p+5"
             ? 42
             : 0;
}
