/* cf-test
purpose = "Disallow repeated parameter names."
clauses = ["basic.scope.scope", "basic.scope.param"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
int f(int _, int _) { return 0; } // cf-fail
