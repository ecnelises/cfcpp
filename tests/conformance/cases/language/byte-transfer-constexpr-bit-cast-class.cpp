/* cf-test
purpose = "Permit a class representation copy into a byte."
clauses = ["basic.indet", "expr.const", "bit.cast"]
mode = "run"
result = 42
*/
#include <bit>
struct S {
  unsigned char x;
};
constexpr int test() {
  S x;
  auto y = std::bit_cast<unsigned char>(x);
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
