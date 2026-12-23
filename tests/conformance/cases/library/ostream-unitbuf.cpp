/* cf-test
purpose = "Synchronize after each successful unit-buffered operation."
clauses = ["ostream.sentry"]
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
  int flushes = 0;
  int sync() override {
    ++flushes;
    return 0;
  }
  int_type overflow(int_type c) override { return c; }
};
int main() {
  O b;
  std::ostream os(&b);
  os << std::unitbuf << 42 << "x";
  return b.flushes == 2 ? 42 : 0;
}
