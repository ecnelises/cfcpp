/* cf-test
purpose = "A local declared before a failed probe ends with its block."
clauses = ["basic.scope.block", "expr.type.conv"]
mode = "diagnose"
code = "E.lookup.name"
*/
int f() {
  {
    int n = 0;
    int x = (int(n) + 1);
  }
  return n; // cf-fail
}
