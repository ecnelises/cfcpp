/* cf-test
purpose = "Protect an ordinary if condition from redeclaration."
clauses = ["basic.scope", "basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [20, 23, 26]
*/
int main() {
  if (int i = 1) {
    int i = 2; // cf-fail
  }
}
