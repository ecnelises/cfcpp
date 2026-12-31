/* cf-test
purpose = "Disambiguate a grouped empty parameter clause before checking a typedef-name."
clauses = ["basic.scope.block", "dcl.ambig.res"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  typedef void F;
  void(F()); // cf-fail
  return 42;
}
