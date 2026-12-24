/* cf-test
purpose = "Keep indeterminate bits across a conditional temporary."
clauses = ["basic.indet", "expr.const", "bit.cast", "expr.cond"]
mode = "run"
result = 42
*/
#include <bit>
constexpr int test() {
  unsigned char x;
  auto y =
      true ? std::bit_cast<unsigned char>(x) : static_cast<unsigned char>(0);
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
