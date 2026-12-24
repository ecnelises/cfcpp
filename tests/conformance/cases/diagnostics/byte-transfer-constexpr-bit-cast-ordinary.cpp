/* cf-test
purpose = "Disallow an integer result with indeterminate value bits."
clauses = ["basic.indet", "expr.const", "bit.cast"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <bit>
constexpr int test() {
  int n;
  return std::bit_cast<unsigned>(n); // cf-fail
}
static_assert(test() == 42);
int main() { return 42; }
