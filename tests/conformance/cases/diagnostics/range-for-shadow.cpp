/* cf-test
purpose = "Reject redeclaring the loop variable in the outermost range-for block."
clauses = ["stmt.ranged", "basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
void f() {
  int data[1]{};
  for (int item : data) {
    int item = 0; // cf-fail
  }
}
