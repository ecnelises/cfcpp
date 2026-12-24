/* cf-test
purpose = "Reject redeclaration of the range variable in the outermost body"
clauses = ["stmt.expand", "basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
void f() {
  template for (int x : {1, 2}) {
    int x = 42; // cf-fail
  }
}
