/* cf-test
purpose = "Write a delimiter after every assignment through an output stream iterator."
clauses = ["ostream.iterator.ops"]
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
  std::ostream_iterator<int> it(os, ":");
  *it++ = 4;
  *it++ = 2;
  return os.good() && std::string(b.data) == "4:2:" ? 42 : 0;
}
