/* cf-test
purpose = "Check the name of a grouped array declarator."
clauses = ["basic.scope.block", "dcl.ambig.res"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  using F = int;
  int(F[2]); // cf-fail
  return 42;
}
