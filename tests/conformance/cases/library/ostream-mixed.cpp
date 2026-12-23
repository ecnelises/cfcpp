/* cf-test
purpose = "Insert signed, unsigned and numeric boolean values into a character stream."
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
int main() {
  B b;
  std::ostream os(&b);
  os << "value=" << -42 << ' ' << 42U << ' ' << true << ' ' << false;
  return os.good() && std::string(b.data) == "value=-42 42 1 0" ? 42 : 0;
}
