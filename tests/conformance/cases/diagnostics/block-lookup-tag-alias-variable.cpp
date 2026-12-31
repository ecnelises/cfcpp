/* cf-test
purpose = "Keep the alias distinct from its tag when declaring an object."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  struct S {};
  using S = S;
  int S = 0; // cf-fail
  return 42;
}
