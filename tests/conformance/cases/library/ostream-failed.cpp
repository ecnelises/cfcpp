/* cf-test
purpose = "Mark the stream bad on a failed formatted insertion."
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
struct O : std::streambuf {};
int main() {
  O b;
  std::ostream s(&b);
  s << 42;
  return s.bad() && s.fail() ? 42 : 1;
}
