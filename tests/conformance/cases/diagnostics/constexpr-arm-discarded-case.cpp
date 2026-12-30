/* cf-test
purpose = "An outer switch cannot own a case label in a discarded arm."
clauses = ["stmt.label", "stmt.switch"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  switch (2) {
    if constexpr (false) {
    case 2: // cf-fail
      return 1;
    }
  }
  return 42;
}
