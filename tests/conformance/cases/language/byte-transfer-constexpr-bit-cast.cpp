/* cf-test
purpose = "Permit representation transfer before initialization."
clauses = ["basic.indet", "expr.const", "bit.cast"]
mode = "run"
result = 42
*/
#include <bit>
constexpr int test() {
  unsigned char x;
  auto y = std::bit_cast<unsigned char>(x);
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
