/* cf-test
purpose = "Report failbit for an empty source buffer."
clauses = ["ostream.inserters"]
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
struct S : std::streambuf {};
int main() {
  B b;
  S src;
  std::ostream s(&b);
  s << &src;
  return s.fail() && !s.bad() ? 42 : 1;
}
