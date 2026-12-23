/* cf-test
purpose = "Transfer the complete get area to another buffer."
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
struct S : std::streambuf {
  char text[4] = "abc";
  S() { setg(text, text, text + 3); }
};
int main() {
  B b;
  S src;
  std::ostream s(&b);
  s << &src;
  return s.good() && std::string(b.data) == "abc" && src.in_avail() == 0 ? 42
                                                                         : 0;
}
