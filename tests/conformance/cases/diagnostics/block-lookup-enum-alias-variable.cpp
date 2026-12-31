/* cf-test
purpose = "Keep an enum typedef-name from being hidden by a local object."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  enum S { ok };
  using S = S;
  int S = 0; // cf-fail
  return 42;
}
