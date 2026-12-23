/* cf-test
purpose = "Set badbit on insertion of a null buffer pointer."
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
int main() {
  B b;
  std::ostream os(&b);
  std::streambuf *p = nullptr;
  os << p;
  return os.bad() ? 42 : 1;
}
