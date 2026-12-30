/* cf-test
purpose = "Reject a discarded jump into the selected sibling."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  if constexpr (false) {
    goto l; // cf-fail
  } else {
  l:
    return 42;
  }
}
