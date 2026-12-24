/* cf-test
purpose = "Reject a discarded conversion of an explicitly indeterminate byte."
clauses = ["basic.indet", "expr.const", "dcl.attr.indet"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr int test() {
  [[indeterminate]] unsigned char x;
  static_cast<unsigned char>(x); // cf-fail
  return 42;
}
static_assert(test() == 42);
int main() { return 42; }
