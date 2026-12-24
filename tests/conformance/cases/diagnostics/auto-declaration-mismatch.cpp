/* cf-test
purpose = "Multiple declarators in one declaration must replace auto with the same type."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.declaration"
*/
int main() {
  long n = 42;
  auto a = 42, *p = &n; // cf-fail
}
