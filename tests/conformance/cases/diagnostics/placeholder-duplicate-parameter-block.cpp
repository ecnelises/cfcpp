/* cf-test
purpose = "Keep ordinary parameter names protected in the outermost block."
clauses = ["basic.scope", "basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [20, 23, 26]
*/
int f(int x) {
  int x = 0; // cf-fail
  return x;
}
