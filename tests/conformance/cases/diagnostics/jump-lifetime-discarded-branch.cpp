/* cf-test
purpose = "Check a local jump inside a discarded non-template branch."
clauses = ["stmt.dcl", "stmt.if"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  if constexpr (false) {
    goto L; // cf-fail
    int i = 0;
  L:;
  }
  return 42;
}
