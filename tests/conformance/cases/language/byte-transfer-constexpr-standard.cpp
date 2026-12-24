/* cf-test
purpose = "Copy an erroneous standard byte before initializing its value."
clauses = ["basic.indet", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
#include <cstddef>
constexpr int test() {
  std::byte b;
  std::byte c = b;
  c = std::byte{42};
  return int(c);
}
static_assert(test() == 42);
int main() { return 42; }
