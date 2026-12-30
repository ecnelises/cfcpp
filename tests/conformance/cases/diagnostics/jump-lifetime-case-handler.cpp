/* cf-test
purpose = "Reject a case reached by dispatch into a handler."
clauses = ["except.handle", "stmt.switch"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  switch (1) {
    try {
    } catch (...) {
    case 1: // cf-fail
      return 42;
    }
  }
  return 0;
}
