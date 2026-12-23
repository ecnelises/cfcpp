/* cf-test
purpose = "Flush the tied stream before formatted and unformatted output."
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
};
int main() {
  B b;
  O o;
  std::ostream a(&o), s(&b);
  s.tie(&a);
  s.put('!');
  s << 42;
  return o.flushes == 2 ? 42 : 1;
}
