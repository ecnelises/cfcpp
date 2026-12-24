/* cf-test
purpose = "Observe explicitly indeterminate storage in a callee."
clauses = ["basic.indet", "expr.const", "dcl.attr.indet"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr unsigned char pass(unsigned char x) { return x; }
constexpr int test() {
  [[indeterminate]] unsigned char x;
  auto y = pass(x); // cf-fail
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
