/* cf-test
purpose = "Keep namespace variables subject to redeclaration rules."
clauses = ["basic.scope.scope", "basic.scope.namespace"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
int _ = 1;
int _ = 2; // cf-fail
