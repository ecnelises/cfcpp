/* cf-test
purpose = "Let a signed character supply bits for a fresh byte."
clauses = ["basic.indet", "expr.const", "bit.cast"]
mode = "run"
result = 42
*/
#include <bit>
constexpr int test() {
  signed char x;
  auto y = std::bit_cast<unsigned char>(x);
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
