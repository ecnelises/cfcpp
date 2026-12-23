/* cf-test
purpose = "Format the minimum signed 64-bit value without negating it in signed arithmetic."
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
  auto &f = std::use_facet<std::num_put<char>>(s.getloc());
  auto last = f.put(std::ostreambuf_iterator<char>(&b), s, '_',
                    -9223372036854775807LL - 1);
  return !last.failed() && s.width() == 0 &&
                 std::string(b.data) == "-9223372036854775808"
             ? 42
             : 0;
}
