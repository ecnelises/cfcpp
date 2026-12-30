/* cf-test
purpose = "Reject a goto into a try block."
clauses = ["except.handle", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  goto L; // cf-fail
  try {
  L:
    return 42;
  } catch (...) {
    return 0;
  }
}
