/* cf-test
purpose = "Set badbit on unsuccessful synchronization."
clauses = ["ostream.unformatted"]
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
struct O : std::streambuf {
  int sync() override { return -1; }
};
int main() {
  O b;
  std::ostream s(&b);
  s.flush();
  return s.bad() ? 42 : 1;
}
