/* cf-test
purpose = "Reject a goto into a handler."
clauses = ["except.handle", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  goto L; // cf-fail
  try {
  } catch (...) {
  L:
    return 42;
  }
  return 0;
}
