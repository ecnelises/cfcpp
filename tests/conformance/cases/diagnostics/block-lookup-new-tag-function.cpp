/* cf-test
purpose = "Diagnose a function conflict with an alias introducing its own tag."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  using S = struct S;
  int S(int); // cf-fail
  return 42;
}
