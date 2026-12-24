/* cf-test
purpose = "Deducing a function return type does not change its parameter types."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.pattern"
*/
int f(short);
int main() {
  auto (*p)(int) = &f; // cf-fail
}
