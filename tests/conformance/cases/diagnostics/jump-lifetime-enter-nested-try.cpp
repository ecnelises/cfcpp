/* cf-test
purpose = "Reject entering a nested try block from its parent."
clauses = ["except.handle", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  try {
    goto L; // cf-fail
    try {
    L:
      return 42;
    } catch (...) {
    }
  } catch (...) {
  }
  return 0;
}
