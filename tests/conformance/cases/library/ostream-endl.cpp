/* cf-test
purpose = "Resolve a function template manipulator between arithmetic and character insertions."
clauses = ["ostream.manip","over.over"]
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
  os << "hello " << std::hex << 42 << ' ' << std::boolalpha << true
     << std::endl;
  return os.good() && std::string(b.data) == "hello 2a true\n" ? 42 : 0;
}
