/* cf-test
purpose = "Treat signed and unsigned char overloads as characters."
clauses = ["ostream.inserters.character"]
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
  os << static_cast<unsigned char>('A') << static_cast<signed char>('B');
  return os.good() && std::string(b.data) == "AB" ? 42 : 0;
}
