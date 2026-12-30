/* cf-test
purpose = "Reject duplicate labels split between a selected and discarded arm."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  if constexpr (false) {
  l:
    return 0;
  } else {
  l: // cf-fail
    return 42;
  }
}
