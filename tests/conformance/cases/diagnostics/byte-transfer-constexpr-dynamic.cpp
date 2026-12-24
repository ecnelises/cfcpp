/* cf-test
purpose = "Reject a value read from indeterminate dynamic storage."
clauses = ["basic.indet", "expr.const", "expr.new"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int test() {
  auto p = new unsigned char;
  unsigned char y = *p; // cf-fail
  delete p;
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
