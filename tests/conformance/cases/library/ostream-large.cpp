/* cf-test
purpose = "Insert the largest unsigned long long and an exact long double fraction."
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
  os << 1LL << ' ' << 18446744073709551615ULL << ' '
     << static_cast<long double>(0.25);
  return os.good() && std::string(b.data) == "1 18446744073709551615 0.25" ? 42
                                                                           : 0;
}
