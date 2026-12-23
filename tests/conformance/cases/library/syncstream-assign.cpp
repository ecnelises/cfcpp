/* cf-test
purpose = "Emit the previous sequence before assigning the next stream by move."
clauses = ["syncstream.syncbuf.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream x, y;
  std::osyncstream a(x), b(y);
  a << 4;
  b << 2;
  a = std::move(b);
  if (x.str() != "4" || !y.str().empty() || b.get_wrapped())
    return 1;
  a << '!';
  a.emit();
  return y.str() == "2!" ? 42 : 2;
}
