/* cf-test
purpose = "An extra pointer operator cannot match a scalar pointee."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.pattern"
*/
int main() {
  int n = 42;
  auto **p = &n; // cf-fail
}
