/* cf-test
purpose = "Reject reading an explicitly indeterminate byte."
clauses = ["basic.indet", "expr.const", "dcl.attr.indet"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr int test() {
  [[indeterminate]] unsigned char x;
  auto y = x; // cf-fail
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
