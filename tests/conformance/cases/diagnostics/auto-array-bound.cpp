/* cf-test
purpose = "A fixed bound in a reference declarator must match the initializer."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.pattern"
*/
int main() {
  int a[3]{};
  auto(&r)[2] = a; // cf-fail
}
