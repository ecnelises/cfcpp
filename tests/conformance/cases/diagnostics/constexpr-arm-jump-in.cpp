/* cf-test
purpose = "Reject entry into a selected constexpr arm from outside."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  goto l; // cf-fail
  if constexpr (true) {
  l:
    return 42;
  }
  return 0;
}
