/* cf-test
purpose = "An intermediate pointer cannot lose its const qualifier during deduction."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.pattern"
*/
int main() {
  int n = 42;
  int *const p = &n;
  auto **q = &p; // cf-fail
}
