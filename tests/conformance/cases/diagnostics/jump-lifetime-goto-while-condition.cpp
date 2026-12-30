/* cf-test
purpose = "Reject bypassing a variable declared in a loop condition."
clauses = ["stmt.dcl", "stmt.while"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  goto L; // cf-fail
  while (int x = 42) {
  L:
    return x;
  }
}
