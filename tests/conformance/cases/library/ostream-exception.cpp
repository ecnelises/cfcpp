/* cf-test
purpose = "Rethrow the original exception when badbit is requested."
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
  int_type overflow(int_type) override { throw 42; }
};
int main() {
  O b;
  std::ostream s(&b);
  s.exceptions(s.badbit);
  try {
    s.put('x');
  } catch (int e) {
    return s.bad() ? e : 1;
  }
  return 2;
}
