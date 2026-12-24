/* cf-test
purpose = "Reject deduction from a void expression."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.auto"
years = [23, 26]
*/
void f() {}
int main() {
  auto x = auto(f()); // cf-fail
  return 42;
}
