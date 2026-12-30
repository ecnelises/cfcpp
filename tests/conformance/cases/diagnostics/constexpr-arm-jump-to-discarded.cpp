/* cf-test
purpose = "Reject a jump into the unselected sibling."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  if constexpr (true) {
    goto l; // cf-fail
  } else {
  l:
    return 42;
  }
  return 0;
}
