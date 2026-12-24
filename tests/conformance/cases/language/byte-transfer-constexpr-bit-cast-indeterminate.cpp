/* cf-test
purpose = "Let a bit cast transfer an explicitly indeterminate representation."
clauses = ["basic.indet", "expr.const", "bit.cast", "dcl.attr.indet"]
mode = "run"
result = 42
years = [26]
*/
#include <bit>
constexpr int test() {
  [[indeterminate]] unsigned char x;
  auto y = std::bit_cast<unsigned char>(x);
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
