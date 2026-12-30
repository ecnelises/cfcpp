/* cf-test
purpose = "Check declarations between a discarded branch and a label outside it."
clauses = ["stmt.dcl", "stmt.if"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  if constexpr (false) {
    goto L; // cf-fail
  }
  int x = 42;
L:
  return x;
}
