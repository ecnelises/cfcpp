/* cf-test
purpose = "Check every intervening declaration even when the first has vacuous initialization."
clauses = ["stmt.dcl", "stmt.goto"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  goto L; // cf-fail
  int a;
  int y = 2;
L:
  return 42;
}
