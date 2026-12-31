/* cf-test
purpose = "Reject a variable redeclaring a typedef-name."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  typedef int F;
  int F = 42; // cf-fail
  return 42;
}
