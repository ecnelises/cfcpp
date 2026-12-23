/* cf-test
purpose = "Rebind a moved stream to its new internal buffer and disassociate the source."
clauses = ["syncstream.osyncstream.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream b;
  std::osyncstream a(b);
  a << 4;
  std::osyncstream s(std::move(a));
  s << 2;
  s.emit();
  return a.get_wrapped() == nullptr && b.str() == "42" ? 42 : 2;
}
