/* cf-test
purpose = "Reject bypassing a variable declared in an if condition."
clauses = ["stmt.dcl", "stmt.if"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  goto L; // cf-fail
  if (int x = 42) {
  L:
    return x;
  }
}
