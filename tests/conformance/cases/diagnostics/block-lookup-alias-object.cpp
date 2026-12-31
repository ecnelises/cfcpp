/* cf-test
purpose = "Reject an object redeclaring a block type alias."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  using F = int;
  int F = 42; // cf-fail
  return 42;
}
