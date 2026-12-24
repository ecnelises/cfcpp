/* cf-test
purpose = "A forwarding reference and a value must deduce one common placeholder."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.declaration"
*/
int main() {
  int n = 42;
  auto a = n, &&b = n; // cf-fail
}
