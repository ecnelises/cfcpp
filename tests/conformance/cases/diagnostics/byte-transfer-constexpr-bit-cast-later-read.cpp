/* cf-test
purpose = "Check subsequent access to an indeterminate representation."
clauses = ["basic.indet", "expr.const", "bit.cast", "dcl.attr.indet"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <bit>
constexpr int test() {
  [[indeterminate]] unsigned char x;
  auto y = std::bit_cast<unsigned char>(x);
  auto z = y; // cf-fail
  z = 42;
  return z;
}
static_assert(test() == 42);
int main() { return 42; }
