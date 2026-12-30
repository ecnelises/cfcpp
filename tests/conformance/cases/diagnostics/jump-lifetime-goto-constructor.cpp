/* cf-test
purpose = "Reject bypassing a nontrivial constructor with an empty body."
clauses = ["stmt.dcl", "class.ctor"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  goto L; // cf-fail
  struct X {
    X() {}
  };
  X x;
L:
  return 42;
}
