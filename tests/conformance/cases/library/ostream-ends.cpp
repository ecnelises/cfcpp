/* cf-test
purpose = "Embed a zero character without terminating the output sequence."
clauses = ["ostream.manip"]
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
int main() {
  B b;
  std::ostream os(&b);
  os << 'a' << std::ends << 'b' << std::flush;
  return b.data[0] == 'a' && b.data[1] == 0 && b.data[2] == 'b' ? 42 : 1;
}
