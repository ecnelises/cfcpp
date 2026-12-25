/* cf-test
purpose = "Retrying a sizeof operand as an expression leaves the original parameter scope intact."
clauses = ["basic.scope.param", "basic.scope.block", "expr.sizeof"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int f(int x) {
  auto y = sizeof(int(x));
  int x = 42; // cf-fail
  return x + int(y);
}
