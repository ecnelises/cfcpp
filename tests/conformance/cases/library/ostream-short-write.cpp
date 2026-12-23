/* cf-test
purpose = "Report badbit for a short block write."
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
int main() {
  B b;
  std::ostream os(&b);
  char data[240]{};
  os.write(data, 240);
  return os.bad() ? 42 : 1;
}
