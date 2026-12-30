/* cf-test
purpose = "Reject entry into an inner if constexpr from a discarded outer statement."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  if constexpr (false) {
    goto l; // cf-fail
    if constexpr (true) {
    l:
      return 1;
    }
  }
  return 42;
}
