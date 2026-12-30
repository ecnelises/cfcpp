/* cf-test
purpose = "Reject bypassing an initializer in a lambda body."
clauses = ["stmt.dcl", "expr.prim.lambda"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  return [] {
    goto L; // cf-fail
    int i = 42;
  L:
    return i;
  }();
}
