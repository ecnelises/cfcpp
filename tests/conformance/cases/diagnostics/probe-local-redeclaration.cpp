/* cf-test
purpose = "A failed parameter parse cannot start a new block scope for subsequent declarations."
clauses = ["basic.scope.block", "basic.scope.param", "expr.type.conv"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int f() {
  int x = 1;
  int y = (int(x) + 2);
  int x = 2; // cf-fail
  return x + y;
}
