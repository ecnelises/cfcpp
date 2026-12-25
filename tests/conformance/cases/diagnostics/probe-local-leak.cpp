/* cf-test
purpose = "A local ends at its function boundary after a parenthesized conversion."
clauses = ["basic.scope.block", "expr.type.conv"]
mode = "diagnose"
code = "E.lookup.name"
*/
int f() {
  int value = 1;
  return (int(0) + value);
}
int g() { return value; } // cf-fail
