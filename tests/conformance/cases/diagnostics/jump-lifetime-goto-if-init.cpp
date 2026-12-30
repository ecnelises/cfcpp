/* cf-test
purpose = "Reject bypassing an if initializer."
clauses = ["stmt.dcl", "stmt.if"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  goto L; // cf-fail
  if (int x = 1; true) {
  L:
    return x;
  }
}
