/* cf-test
purpose = "Reject an indeterminate value read in earlier dialects."
clauses = ["basic.indet", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [20, 23]
*/
constexpr int test() {
  unsigned char x;
  auto y = x; // cf-fail
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
