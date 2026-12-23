/* cf-test
purpose = "Run the copy callback before setting the incoming exception mask."
clauses = ["basic.ios.members","ios.base.callback"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct B : std::streambuf {};
int seq = 0;
void cb(std::ios_base::event e, std::ios_base &s, int n) {
  if (e == s.copyfmt_event)
    seq = n;
}
int main() {
  B b;
  std::ios x(&b), y(&b);
  x.register_callback(cb, 42);
  x.exceptions(x.failbit);
  y.setstate(y.failbit);
  try {
    y.copyfmt(x);
  } catch (const std::ios_base::failure &) {
    return y.fail() && y.exceptions() == x.failbit ? seq : 0;
  }
  return 1;
}
