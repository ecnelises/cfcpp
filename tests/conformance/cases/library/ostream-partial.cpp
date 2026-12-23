/* cf-test
purpose = "Keep the rejected character at the start of the get area."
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
struct D : std::streambuf {
  char text[2];
  D() { setp(text, text + 2); }
};
int main() {
  D b;
  S src;
  std::ostream s(&b);
  s << &src;
  return s.good() && b.text[1] == 'b' && src.sgetc() == 'c' ? 42 : 0;
}
