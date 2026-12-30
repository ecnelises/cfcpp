/* cf-test
purpose = "Reject a case reached by dispatch into a try block."
clauses = ["except.handle", "stmt.switch"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  switch (1) {
    try {
    case 1: // cf-fail
      return 42;
    } catch (...) {
    }
  }
  return 0;
}
